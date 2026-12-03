// Era Arena Esports: setelah gedung milik sendiri, zaman berubah (HP pintar & game online) dan rental PS
// pelan-pelan sepi. Juragan membangun Arena Esports di lantai 2: unit PS4/PC gaming, tim esports binaan,
// liga mingguan 3 tingkat (kota, provinsi, nasional) yang disiarkan langsung, dan kontrak sponsor.
// Belum ada aset 3D khusus: unit memakai model lama (lihat Docs/RANCANGAN_B_C.md, tahap B2).

#include "JRGameMode.h"
#include "JRLang.h"
#include "Misc/CommandLine.h"

#include "JRSound.h"
#include "JRStation.h"
#include "JRBlockout.h"
#include "Components/TextRenderComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimSequence.h"

namespace JRLocal_Arena
{
	const FLinearColor Good(0.36f, 0.79f, 0.54f);
	const FLinearColor Bad(0.94f, 0.42f, 0.36f);
	const FLinearColor Info(0.37f, 0.70f, 1.f);
	constexpr float ArenaPrice = 40000000.f;
	constexpr int32 Gen4PerUnit = 300000;
	constexpr int32 TeamMax = 5;		// pemain yang turun bertanding
	constexpr int32 RosterMax = 7;		// pemain dalam roster (2 cadangan)
	constexpr int32 NumOpp = 9;			// 3 tim lawan per tingkat liga
	constexpr int32 NumNames = 16;
	constexpr int32 EndArena = 128, EndNasional = 256;	// bit SeenEndings
	constexpr int32 WinsToPromote = 3;
}
using namespace JRLocal_Arena;

FString AJRGameMode::PlayerName(int32 i)
{
	// Nama panggung pemain kampung (nama diri, tidak diterjemahkan)
	static const TCHAR* Names[NumNames] = {
		TEXT("Bayu \"Kilat\""), TEXT("Dimas \"Joki\""), TEXT("Rina \"Ratu\""), TEXT("Agung \"Bocil\""),	// JRNOWRAP
		TEXT("Fajar \"Sniper\""), TEXT("Putri \"Combo\""), TEXT("Rizky \"Turbo\""), TEXT("Sari \"Shadow\""),	// JRNOWRAP
		TEXT("Andi \"Kapten\""), TEXT("Tegar \"Tank\""), TEXT("Wulan \"Ninja\""), TEXT("Ucup \"Lag\""),	// JRNOWRAP
		TEXT("Doni \"Raja\""), TEXT("Nisa \"Flash\""), TEXT("Eko \"Sultan\""), TEXT("Gilang \"Macan\""),	// JRNOWRAP
	};
	return Names[FMath::Clamp(i, 0, NumNames - 1)];
}

FString AJRGameMode::LocationName() const
{
	return ArenaStep >= 2 ? FString(JRT(TEXT("ARENA ESPORTS"))) : FString(JRT(*Layout().Name));
}

float AJRGameMode::ArenaSpawnMul() const
{
	if (ArenaStep == 1 || (ArenaStep == 2 && !bGen4))
	{
		// Zaman HP pintar: pengunjung turun 2% per hari sampai -30%, sampai unit generasi baru terpasang.
		return FMath::Max(0.7f, 1.f - 0.02f * (Day - ArenaDay));
	}
	return bGen4 ? 1.15f : 1.f;
}

static float TeamAvg(const TArray<float>& A)
{
	if (A.Num() == 0) return 0.f;
	float S = 0.f;
	for (float V : A) S += V;
	return S / A.Num();
}

/* ---------- Pagi hari ---------- */

void AJRGameMode::ArenaMorning()
{
	if (PromoId > 0 || bBalance || Choices.Num() > 0) return;
	auto Pay = [this](float Amount) { Money -= Amount; Stats.Stock += Amount; };

	// 1. Zaman berubah: setelah gedung milik sendiri dan Bang Joni tutup (atau 3 minggu setelah gedung dibeli)
	if (ArenaStep == 0 && SagaStep == 2 && (RivalPower < 0 || Day >= SagaDeadline + 21))
	{
		ArenaStep = 1;
		ArenaDay = Day;
		PushChoice(JRT(TEXT("Zaman berubah")),
			JRT(TEXT("Adik menunjukkan HP barunya. \"Kak, sekarang anak-anak main game online di HP. Teman-temanku jarang ke rental lagi...\" Pengunjung mulai berkurang sedikit demi sedikit.")),
			{ JRT(TEXT("\"Kalau begitu, kita bikin yang nggak bisa dimainkan di HP\"")) },
			{ [this]() { AddToast(JRT(TEXT("Ide baru: Arena Esports di lantai 2. Lihat HP > Toko.")), Info); } });
		return;
	}
	if (ArenaStep < 2) return;

	SyncTeamArrays();

	// 2. Pemain kampung ingin gabung tim (tiap 2 hari sampai roster 7 orang: 5 bertanding + 2 cadangan)
	if (TeamName.Num() < RosterMax && Day >= ArenaOfferDay + 2)
	{
		ArenaOfferDay = Day;
		TArray<int32> Free;
		for (int32 i = 0; i < NumNames; ++i) if (!TeamName.Contains(i)) Free.Add(i);
		const int32 Who = Free[FMath::RandRange(0, Free.Num() - 1)];
		const float Skill = FMath::FRandRange(30.f, 55.f) + 5.f * LeagueTier;
		const int32 Spec = FMath::RandRange(0, 2);
		const int32 Wage = FMath::RoundToInt((100000.f + Skill * 3000.f) / 10000.f) * 10000;
		PushChoice(JRT(TEXT("Calon pemain tim")),
			JRPrintf(JRT(TEXT("%s, langganan setia rentalmu, ingin masuk tim esports. Kemampuan %d/100, jago game %s, minta gaji %s per minggu.")), *PlayerName(Who), FMath::RoundToInt(Skill), *GameName(Spec), *JRFormatRp(Wage)),
			{ JRT(TEXT("Rekrut")), JRT(TEXT("Nanti dulu")) },
			{ [this, Who, Skill, Wage, Spec]()
			  {
				  TeamName.Add(Who); TeamSkill.Add(Skill); TeamMorale.Add(70.f); TeamWage.Add(Wage); TeamSpec.Add(Spec); TeamFatigue.Add(0.f);
				  AddToast(JRPrintf(JRT(TEXT("%s resmi bergabung! Roster: %d/%d pemain.")), *PlayerName(Who), TeamName.Num(), RosterMax), Good);
			  },
			  []() {} });
		return;
	}

	// 3. Juragan Cup: turnamen terbuka yang digelar di arenamu (diputar hari Minggu bila sudah disiapkan)
	if (CupPending > 0 && Day % 7 == 0) { RunCup(); return; }
	if (CupPending == 0 && (Trophies >= 1 || LeagueTier >= 1) && Day % 28 == 24 && TeamName.Num() >= 3)
	{
		PushChoice(JRT(TEXT("Gelar Juragan Cup?")),
			JRT(TEXT("Banyak tim dari luar kota ingin bertanding di arenamu. Mau gelar turnamen terbuka Minggu ini? Tim membayar biaya daftar, penonton membeli tiket, dan timmu ikut bertanding.")),
			{ JRT(TEXT("Juragan Cup Besar: 16 tim, hadiah Rp 5.000.000")), JRT(TEXT("Juragan Cup Kecil: 8 tim, hadiah Rp 2.000.000")), JRT(TEXT("Lain kali")) },
			{ [this]() { CupPending = 16; AddToast(JRT(TEXT("Pendaftaran Juragan Cup dibuka! Digelar hari Minggu.")), Good); },
			  [this]() { CupPending = 8; AddToast(JRT(TEXT("Pendaftaran Juragan Cup dibuka! Digelar hari Minggu.")), Good); },
			  []() {} });
		return;
	}

	// 4. Liga tiap Sabtu (butuh minimal 3 pemain): pilih susunan, lalu strategi
	if (Day % 7 == 6 && TeamName.Num() >= 3 && LeagueTier < 3) { ArenaMatchDay(); return; }

	// 4. Sponsor (tiap 2 minggu bila belum ada kontrak)
	if (SponsorId < 0 && TeamName.Num() >= 3 && Day >= SponsorEnd + 7 && FMath::FRand() < 0.5f)
	{
		const int32 Id = FMath::RandRange(0, 2);
		const TCHAR* Names[] = { TEXT("Minuman Segar Jaya"), TEXT("Toko HP Sinar Terang"), TEXT("Kerupuk Renyah Bu Tini") };	// JRNOWRAP merek fiktif
		const float Daily = 150000.f * (LeagueTier + 1);
		const FString Cond = Id == 0 ? FString(JRT(TEXT("syarat: tim menang minimal sekali dalam 2 minggu")))
			: Id == 1 ? FString(JRT(TEXT("syarat: reputasi tetap 85 ke atas")))
			: FString(JRT(TEXT("syarat: MCB tidak turun lebih dari 3 kali")));
		PushChoice(JRT(TEXT("Tawaran sponsor")),
			JRPrintf(JRT(TEXT("%s ingin mensponsori timmu selama 14 hari: %s per hari, %s.")), Names[Id], *JRFormatRp(Daily), *Cond),
			{ JRT(TEXT("Tanda tangan kontrak")), JRT(TEXT("Tolak")) },
			{ [this, Id]() { SponsorId = Id; SponsorEnd = Day + 14; SponsorMark = Id == 0 ? Trophies * 100 + LeagueWins : 0; AddToast(JRT(TEXT("Kontrak sponsor ditandatangani. Logo sponsor terpasang di panggung!")), Good); },
			  [this]() { SponsorEnd = Day; } });
		return;
	}

	// 5. Pemain bintang dibajak tim kota
	for (int32 i = 0; i < TeamName.Num(); ++i)
	{
		if (TeamSkill[i] < 75.f || FMath::FRand() > 0.08f) continue;
		const float Fee = 2000000.f;
		PushChoice(JRT(TEXT("Pemain bintang ditawar")),
			JRPrintf(JRT(TEXT("Tim besar dari kota menawar %s dengan gaji tiga kali lipat.")), *PlayerName(TeamName[i])),
			{ JRT(TEXT("Naikkan gajinya dua kali lipat")), JRPrintf(JRT(TEXT("Lepas dengan uang transfer %s")), *JRFormatRp(Fee)) },
			{ [this, i]() { if (TeamWage.IsValidIndex(i)) { TeamWage[i] *= 2; TeamMorale[i] = 100.f; } AddToast(JRT(TEXT("Ia memilih bertahan. \"Arena ini rumahku, Bos.\"")), Good); },
			  [this, i, Fee]()
			  {
				  if (!TeamName.IsValidIndex(i)) return;
				  Money += Fee; Stats.Bonus += Fee;
				  AddToast(JRPrintf(JRT(TEXT("%s pindah ke tim kota. Uang transfer masuk kas.")), *PlayerName(TeamName[i])), Info);
				  TeamName.RemoveAt(i); TeamSkill.RemoveAt(i); TeamMorale.RemoveAt(i); TeamWage.RemoveAt(i);
				  if (TeamSpec.IsValidIndex(i)) TeamSpec.RemoveAt(i);
				  if (TeamFatigue.IsValidIndex(i)) TeamFatigue.RemoveAt(i);
			  } });
		return;
	}
}

/* ---------- Turnamen: lawan, game, susunan ---------- */

void AJRGameMode::SyncTeamArrays()
{
	while (TeamSpec.Num() < TeamName.Num()) TeamSpec.Add(FMath::RandRange(0, 2));
	while (TeamFatigue.Num() < TeamName.Num()) TeamFatigue.Add(0.f);
	TeamSpec.SetNum(TeamName.Num());
	TeamFatigue.SetNum(TeamName.Num());
}

FString AJRGameMode::OppName(int32 i)
{
	// 3 tim per tingkat: Liga Kota, Liga Provinsi, Liga Nasional (nama fiktif)
	static const TCHAR* Names[NumOpp] = {
		TEXT("Bocil Gaming Kemayoran"), TEXT("Warnet Sinar Jaya"), TEXT("Kopi Pagi Esports"),	// JRNOWRAP
		TEXT("Macan Pantura"), TEXT("Garuda Muda"), TEXT("Elang Selatan"),	// JRNOWRAP
		TEXT("Naga Ibukota"), TEXT("Raja Kandang"), TEXT("Bintang Timur Pro"),	// JRNOWRAP
	};
	return Names[FMath::Clamp(i, 0, NumOpp - 1)];
}

FString AJRGameMode::GameName(int32 g)
{
	return g == 0 ? FString(JRT(TEXT("Bola"))) : g == 1 ? FString(JRT(TEXT("Fighting"))) : FString(JRT(TEXT("Balap")));
}

static float EffSkill(const AJRGameMode* G, int32 i, int32 Game)
{
	const float Base = G->TeamSkill[i] * (1.f - G->TeamFatigue[i] / 250.f);
	return Base + (G->TeamSpec[i] == Game ? 8.f : 0.f);
}

TArray<int32> AJRGameMode::PickLineup(int32 Mode, int32 Game) const
{
	// Mode 0: terkuat, 1: istirahatkan yang lelah, 2: utamakan spesialis game ini
	TArray<int32> Idx;
	for (int32 i = 0; i < TeamName.Num(); ++i) Idx.Add(i);
	Idx.Sort([this, Mode, Game](int32 A, int32 B)
	{
		auto Score = [this, Mode, Game](int32 i)
		{
			float S = EffSkill(this, i, Game);
			if (Mode == 1) S -= TeamFatigue[i] * 0.6f;
			if (Mode == 2 && TeamSpec[i] == Game) S += 15.f;
			return S;
		};
		return Score(A) > Score(B);
	});
	Idx.SetNum(FMath::Min(Idx.Num(), TeamMax));
	return Idx;
}

void AJRGameMode::ArenaMatchDay()
{
	SyncTeamArrays();
	const TCHAR* Tiers[] = { TEXT("Liga Kota"), TEXT("Liga Provinsi"), TEXT("Liga Nasional") };	// JRNOWRAP diterjemahkan saat ditampilkan
	// Lawan: rival yang pernah mengalahkan kita lebih sering muncul lagi (laga balas dendam)
	const int32 Base = LeagueTier * 3;
	MatchOpp = (RivalTeam >= Base && RivalTeam < Base + 3 && FMath::FRand() < 0.35f) ? RivalTeam : Base + FMath::RandRange(0, 2);
	MatchGame = FMath::RandRange(0, 2);
	int32 Spec = 0, Tired = 0;
	for (int32 i = 0; i < TeamName.Num(); ++i) { if (TeamSpec[i] == MatchGame) ++Spec; if (TeamFatigue[i] >= 50.f) ++Tired; }
	const bool bRival = MatchOpp == RivalTeam;
	const FString Body = JRPrintf(JRT(TEXT("%s: timmu melawan %s di game %s (menang %d/%d untuk naik tingkat). Spesialis %s di roster: %d. Pemain kelelahan: %d.")),
		JRT(Tiers[LeagueTier]), *OppName(MatchOpp), *GameName(MatchGame), LeagueWins, WinsToPromote, *GameName(MatchGame), Spec, Tired)
		+ (bRival ? FString(TEXT(" ")) + JRT(TEXT("Ini laga balas dendam! Penonton datang lebih banyak.")) : FString());
	PushChoice(JRPrintf(JRT(TEXT("Laga Sabtu: vs %s")), *OppName(MatchOpp)), Body,
		{ JRT(TEXT("Susunan terkuat")), JRT(TEXT("Istirahatkan pemain lelah")), JRPrintf(JRT(TEXT("Utamakan spesialis %s")), *GameName(MatchGame)) },
		{ [this]() { MatchLineup = 0; }, [this]() { MatchLineup = 1; }, [this]() { MatchLineup = 2; } }, true);
	PushChoice(JRT(TEXT("Strategi pertandingan")),
		JRT(TEXT("Laga disiarkan langsung dari arenamu dan tribun mulai penuh. Strategi apa?")),
		{ JRT(TEXT("Main agresif")), JRT(TEXT("Main aman")), JRT(TEXT("Fokus hiburan siaran")) },
		{ [this]() { ArenaMatch(0); }, [this]() { ArenaMatch(1); }, [this]() { ArenaMatch(2); } });
}

/* ---------- Pertandingan liga ---------- */

void AJRGameMode::ArenaMatch(int32 Strategy)
{
	SyncTeamArrays();
	const TArray<int32> Lineup = PickLineup(MatchLineup, MatchGame);
	float Sum = 0.f, Mor = 0.f;
	for (int32 i : Lineup) { Sum += EffSkill(this, i, MatchGame); Mor += TeamMorale[i]; }
	const float N = FMath::Max(1, Lineup.Num());
	const float Avg = FMath::Min(100.f, Sum / N) * (0.8f + 0.25f * Mor / N / 100.f) * (Lineup.Num() >= TeamMax ? 1.f : 0.9f);
	const float Opp = 50.f + 17.f * LeagueTier + (MatchOpp % 3 - 1) * 4.f + FMath::FRandRange(-6.f, 6.f);
	const float Luck = Strategy == 0 ? FMath::FRandRange(-18.f, 18.f) : Strategy == 1 ? FMath::FRandRange(-6.f, 6.f) : FMath::FRandRange(-12.f, 8.f);
	const bool bWin = Avg + Luck >= Opp;
	const bool bRival = MatchOpp == RivalTeam;
	for (int32 i : Lineup) TeamFatigue[i] = FMath::Min(100.f, TeamFatigue[i] + 30.f);

	// Skor sesuai jenis game (selisih besar = skor telak)
	const float Gap = FMath::Abs(Avg + Luck - Opp);
	const int32 Big = Gap > 12.f ? 2 : Gap > 5.f ? 1 : 0;
	int32 Us, Them;
	if (MatchGame == 0) { const int32 W = 1 + Big + FMath::RandRange(0, 1); const int32 L = FMath::RandRange(0, FMath::Max(0, W - 1 - Big)); Us = bWin ? W : L; Them = bWin ? L : W; }
	else if (MatchGame == 1) { const int32 L = FMath::Clamp(2 - Big, 0, 2); Us = bWin ? 3 : L; Them = bWin ? L : 3; }
	else { Us = bWin ? 1 : 2 + Big; Them = bWin ? 2 + Big : 1; }	// balap: posisi finis pembalap terbaik
	LastScore = MatchGame == 2
		? JRPrintf(JRT(TEXT("BALAP: %s finis ke-%d, %s ke-%d")), *RentalName, Us, *OppName(MatchOpp), Them)
		: FString::Printf(TEXT("%s  %d - %d  %s"), *RentalName, Us, Them, *OppName(MatchOpp));

	// Penonton bertiket + donasi siaran
	const int32 Crowd = FMath::RoundToInt((40.f + 60.f * LeagueTier) * (0.5f + Rep / 100.f) * (bRival ? 1.5f : 1.f) * FMath::FRandRange(0.85f, 1.15f));
	LastCrowd = Crowd;
	const float Tiket = Crowd * 5000.f * (LeagueTier + 1);
	const float Donasi = FMath::RoundToFloat((Avg * 3000.f * (LeagueTier + 1) * (Strategy == 2 ? 1.8f : 1.f) + (bWin ? 100000.f : 0.f)) / 1000.f) * 1000.f;
	Money += Donasi + Tiket; Stats.Side += Donasi + Tiket;
	JRSound::Play2D(this, TEXT("SFX_TV_Gol"), 0.8f);
	if (bAutoTest) UE_LOG(LogTemp, Display, TEXT("JR_ARENA laga tingkat=%d lawan=%s game=%d susunan=%d strategi=%d tim=%.0f kuat=%.0f menang=%d skor=[%s] penonton=%d tiket=%.0f donasi=%.0f"),
		LeagueTier, *OppName(MatchOpp), MatchGame, MatchLineup, Strategy, Avg + Luck, Opp, bWin ? 1 : 0, *LastScore, Crowd, Tiket, Donasi);
	for (int32 i : Lineup) TeamMorale[i] = FMath::Clamp(TeamMorale[i] + (bWin ? 10.f : -10.f), 0.f, 100.f);
	if (bWin)
	{
		const float Prize = 1000000.f * (LeagueTier + 1) + (bRival ? 1000000.f : 0.f);
		Money += Prize; Stats.Bonus += Prize;
		Stats.RepDelta += bRival ? 5.f : 3.f;
		AddXp(40);
		++LeagueWins;
		if (bRival) RivalTeam = -1;
		AddToast(JRPrintf(JRT(TEXT("MENANG %s! Hadiah %s, tiket %d penonton %s, donasi %s.")), *LastScore, *JRFormatRp(Prize), Crowd, *JRFormatRp(Tiket), *JRFormatRp(Donasi)), Good);
		if (bRival) AddToast(JRT(TEXT("Dendam terbalas! Rival dikalahkan di depan penonton sendiri. Reputasi +5")), Good);
		if (LeagueWins >= WinsToPromote)
		{
			LeagueWins = 0;
			++LeagueTier;
			++Trophies;
			RivalTeam = -1;
			Celebrate();
			JRSound::Play2D(this, TEXT("SFX_Kaset_Emas"), 0.9f);
			if (LeagueTier >= 3)
			{
				if (!(SeenEndings & EndNasional))
				{
					SeenEndings |= EndNasional;
					UnlockEnding(TEXT("nasional"), JRT(TEXT("Piala nasional diangkat di panggung arenamu. Anak-anak yang dulu main PS1 di garasi kini juara Indonesia, dan seluruh kampung nobar di depan layar besar.")));
				}
			}
			else AddToast(JRT(TEXT("Piala diraih! Timmu naik ke liga tingkat berikutnya.")), Good);
		}
	}
	else
	{
		RivalTeam = MatchOpp;
		AddToast(JRPrintf(JRT(TEXT("Kalah %s. %s jadi rival timmu! Tiket %s, donasi %s.")), *LastScore, *OppName(MatchOpp), *JRFormatRp(Tiket), *JRFormatRp(Donasi)), Bad);
	}
}

/* ---------- Juragan Cup: turnamen terbuka di arena sendiri ---------- */

void AJRGameMode::RunCup()
{
	SyncTeamArrays();
	const int32 Teams = CupPending;
	CupPending = 0;
	const float Prize = Teams >= 16 ? 5000000.f : 2000000.f;
	const float Fee = 250000.f * (Teams - 1);
	const int32 Crowd = FMath::RoundToInt(Teams * 12.f * (0.5f + Rep / 100.f) * FMath::FRandRange(0.9f, 1.2f));
	const float Tiket = Crowd * 10000.f;
	LastCrowd = Crowd;
	// Timmu bertanding di bagan gugur: tiap babak lawan makin kuat
	const int32 Rounds = Teams >= 16 ? 4 : 3;
	const TArray<int32> Lineup = PickLineup(1, FMath::RandRange(0, 2));
	float Sum = 0.f;
	for (int32 i : Lineup) Sum += TeamSkill[i] * (1.f - TeamFatigue[i] / 250.f);
	const float Ours = Sum / FMath::Max(1, Lineup.Num());
	int32 Reached = 0;
	for (int32 r = 0; r < Rounds; ++r)
	{
		const float Opp = 45.f + 10.f * r + 8.f * FMath::Min(LeagueTier, 2) + FMath::FRandRange(-10.f, 10.f);
		if (Ours + FMath::FRandRange(-10.f, 10.f) < Opp) break;
		++Reached;
	}
	for (int32 i : Lineup) TeamFatigue[i] = FMath::Min(100.f, TeamFatigue[i] + 20.f * FMath::Max(1, Reached));
	const bool bChamp = Reached >= Rounds;
	// Hadiah dibayar penyelenggara (kamu); bila timmu juara, hadiah kembali ke kas
	const float Net = Fee + Tiket - (bChamp ? 0.f : Prize);
	Money += Net; Stats.Side += Net;
	Stats.RepDelta += bChamp ? 6.f : 3.f;
	AddXp(bChamp ? 60 : 30);
	if (bChamp) { ++CupWins; ++Trophies; Celebrate(); JRSound::Play2D(this, TEXT("SFX_Kaset_Emas"), 0.9f); }
	const TCHAR* Stage[] = { TEXT("babak pertama"), TEXT("babak kedua"), TEXT("perempat final"), TEXT("semifinal"), TEXT("final") };	// JRNOWRAP diterjemahkan saat ditampilkan
	const FString Result = bChamp ? FString(JRT(TEXT("TIMMU JUARA JURAGAN CUP! Piala tetap di rumah sendiri.")))
		: JRPrintf(JRT(TEXT("Timmu terhenti di %s.")), JRT(Stage[FMath::Clamp(Rounds >= 4 ? (Reached == 0 ? 0 : Reached + 1) : Reached + 2, 0, 4)]));
	LastScore = JRPrintf(JRT(TEXT("JURAGAN CUP: %d tim, %d penonton")), Teams, Crowd);
	if (bAutoTest) UE_LOG(LogTemp, Display, TEXT("JR_ARENA cup tim=%d babak=%d/%d juara=%d penonton=%d bersih=%.0f"), Teams, Reached, Rounds, bChamp ? 1 : 0, Crowd, Net);
	PushChoice(JRT(TEXT("Juragan Cup")),
		JRPrintf(JRT(TEXT("%d tim bertanding seharian di arenamu, ditonton %d orang. Biaya daftar %s, tiket %s, hadiah %s. %s Untung bersih: %s. Reputasi +%d")),
			Teams, Crowd, *JRFormatRp(Fee), *JRFormatRp(Tiket), *JRFormatRp(Prize), *Result, *JRFormatRp(Net), bChamp ? 6 : 3),
		{ JRT(TEXT("Mantap!")) }, { []() {} });
}

/* ---------- Tutup toko ---------- */

void AJRGameMode::ArenaEndDay()
{
	if (PromoId > 0 || ArenaStep < 2) return;
	// Latihan harian: makin semangat makin cepat berkembang (unit generasi baru membantu)
	for (int32 i = 0; i < TeamSkill.Num(); ++i)
	{
		TeamSkill[i] = FMath::Min(100.f, TeamSkill[i] + (0.2f + 0.4f * TeamMorale[i] / 100.f) * (bGen4 ? 1.3f : 1.f));
		TeamMorale[i] = FMath::Clamp(TeamMorale[i] + (TeamMorale[i] > 60.f ? -1.f : 1.f), 0.f, 100.f);
		if (TeamFatigue.IsValidIndex(i)) TeamFatigue[i] = FMath::Max(0.f, TeamFatigue[i] - 12.f);
	}
	// Gaji tim tiap Minggu
	if (Day % 7 == 0 && TeamWage.Num() > 0)
	{
		int32 W = 0;
		for (int32 V : TeamWage) W += V;
		Money -= W; Stats.Stock += W;
		ReportLines.Add(JRPrintf(JRT(TEXT("Gaji tim esports minggu ini: %s")), *JRFormatRp(-W)));
	}
	// Sponsor
	if (SponsorId >= 0)
	{
		const float Daily = 150000.f * (FMath::Min(LeagueTier, 2) + 1);
		Money += Daily; Stats.Bonus += Daily;
		if (SponsorId == 2) SponsorMark += Stats.Trips;
		const bool bBroken = (SponsorId == 1 && Rep < 85.f) || (SponsorId == 2 && SponsorMark > 3);
		const bool bDone = Day >= SponsorEnd;
		if (bBroken)
		{
			Money -= 1000000.f; Stats.RepDelta -= 3.f;
			ReportLines.Add(JRT(TEXT("Syarat sponsor dilanggar: kontrak diputus, denda Rp 1.000.000. Reputasi -3")));
			SponsorId = -1; SponsorEnd = Day;
		}
		else if (bDone)
		{
			const bool bOk = SponsorId != 0 || Trophies * 100 + LeagueWins > SponsorMark || LeagueTier >= 3;
			if (bOk) { Money += 1000000.f; ReportLines.Add(JRT(TEXT("Kontrak sponsor selesai dengan baik. Bonus Rp 1.000.000!"))); }
			else { Stats.RepDelta -= 2.f; ReportLines.Add(JRT(TEXT("Kontrak sponsor selesai tanpa kemenangan. Sponsor kecewa. Reputasi -2"))); }
			SponsorId = -1; SponsorEnd = Day;
		}
		else ReportLines.Add(JRPrintf(JRT(TEXT("Uang sponsor hari ini: %s")), *JRFormatRp(Daily)));
	}
	if (bGen4 && !(SeenEndings & EndArena) && TeamName.Num() >= TeamMax)
	{
		SeenEndings |= EndArena;
		UnlockEnding(TEXT("arena"), JRT(TEXT("Lampu panggung menyala, lima pemain binaanmu duduk di kursi gaming. Dari tiga TV tabung di garasi, kini kamu punya arena esports sendiri.")));
	}
}

/* ---------- Toko ---------- */

void AJRGameMode::AddArenaItems(TArray<FJRShopItem>& Out) const
{
	if (ArenaStep == 1)
		Out.Add({ TEXT("arena"), JRT(TEXT("Renovasi lantai 2: Arena Esports")),
			JRT(TEXT("Panggung, layar besar, dan siaran langsung. Membuka tim esports, liga, dan sponsor.")), (int32)ArenaPrice, FString() });
	if (ArenaStep == 2)
		Out.Add({ TEXT("gen4"), JRT(TEXT("Ganti semua unit ke PS4 & PC gaming")),
			JRT(TEXT("Tarif wajar naik (PS Rp 5.000, PC Rp 6.000, VIP Rp 12.000), kepuasan +6, pengunjung kembali ramai, tim berlatih lebih cepat.")),
			Gen4PerUnit * FMath::Max(1, TotalUnits()), bGen4 ? FString(JRT(TEXT("Sudah dibeli"))) : FString() });
}

bool AJRGameMode::BuyArena(FName Id)
{
	if (Id == TEXT("arena"))
	{
		ArenaStep = 2;
		ArenaOfferDay = Day - 2;
		Celebrate();
		PushChoice(JRT(TEXT("Arena Esports dibuka!")),
			JRT(TEXT("Lantai 2 kini punya panggung, layar besar, dan kamera siaran. Langganan setia mulai bertanya: \"Bos, boleh daftar tim?\"")),
			{ JRT(TEXT("Ayo bentuk tim!")) }, { []() {} });
		return true;
	}
	if (Id == TEXT("gen4"))
	{
		bGen4 = true;
		for (AJRStation* S : Stations) if (S) S->ApplyGen4(true);
		PricePS = FMath::Max(PricePS, 5000); PricePC = FMath::Max(PricePC, 6000); PriceVIP = FMath::Max(PriceVIP, 12000);
		Celebrate();
		AddToast(JRT(TEXT("Semua unit kini PS4 & PC gaming. Anak-anak kembali berdatangan!")), Good);
		return true;
	}
	return false;
}

/* ---------- HP > Info ---------- */

void AJRGameMode::ArenaInfoLines(TArray<FString>& Out) const
{
	if (ArenaStep == 1) Out.Add(JRPrintf(JRT(TEXT("Zaman HP pintar: pengunjung -%d%%. Bangun Arena Esports di HP > Toko.")), FMath::RoundToInt((1.f - ArenaSpawnMul()) * 100.f)));
	if (ArenaStep < 2) return;
	if (!bGen4) Out.Add(JRT(TEXT("Unit masih generasi lama: ganti ke PS4 & PC gaming di HP > Toko.")));
	const TCHAR* Tiers[] = { TEXT("Liga Kota"), TEXT("Liga Provinsi"), TEXT("Liga Nasional"), TEXT("Juara Nasional") };	// JRNOWRAP
	Out.Add(JRPrintf(JRT(TEXT("Tim esports: %d/%d pemain, rata-rata kemampuan %d, semangat %d, kelelahan %d")), TeamName.Num(), RosterMax, FMath::RoundToInt(TeamAvg(TeamSkill)), FMath::RoundToInt(TeamAvg(TeamMorale)), FMath::RoundToInt(TeamAvg(TeamFatigue))));
	if (RivalTeam >= 0) Out.Add(JRPrintf(JRT(TEXT("Rival: %s (balas di laga berikutnya!)")), *OppName(RivalTeam)));
	if (!LastScore.IsEmpty()) Out.Add(JRPrintf(JRT(TEXT("Laga terakhir: %s")), *LastScore));
	if (CupPending > 0) Out.Add(JRPrintf(JRT(TEXT("Juragan Cup %d tim digelar hari Minggu")), CupPending));
	Out.Add(LeagueTier >= 3 ? JRPrintf(JRT(TEXT("%s! Piala: %d")), JRT(Tiers[3]), Trophies)
		: JRPrintf(JRT(TEXT("%s: menang %d/%d, piala %d. Laga tiap Sabtu (minimal 3 pemain).")), JRT(Tiers[LeagueTier]), LeagueWins, WinsToPromote, Trophies));
	if (SponsorId >= 0) Out.Add(JRPrintf(JRT(TEXT("Sponsor aktif sampai hari %d")), SponsorEnd));
}

/* ---------- Uji otomatis: -jrautotest -jrera3 -jrsagatest -jrarenatest ---------- */

void AJRGameMode::RunArenaTest()
{
	SagaStep = 2; RivalPower = -1; Rep = 92.f; Money = 50000000.f;
	int32 Pick = 0;
	auto Drain = [this, &Pick]()
	{
		for (int32 Guard = 0; Choices.Num() > 0 && Guard < 20; ++Guard)
		{
			const int32 N = FMath::Max(1, Choices[0].Labels.Num());
			// Rekrut selalu diterima; strategi liga bergiliran; lainnya bergiliran
			const int32 Opt = Choices[0].Title.Contains(TEXT("Calon")) ? 0 : Pick % N;
			UE_LOG(LogTemp, Display, TEXT("JR_ARENA   dialog \"%s\" -> pilihan %d/%d"), *Choices[0].Title, Opt + 1, N);
			ResolveChoice(Opt);
			++Pick;
		}
	};
	for (int32 D = 61; D <= 420; ++D)
	{
		Day = D;
		Stats = FJRDayStats();
		ArenaMorning();
		Drain();
		if (ArenaStep == 1 && D == 66) { const bool b = BuyItem(TEXT("arena")); UE_LOG(LogTemp, Display, TEXT("JR_ARENA   beli arena=%d spawn sebelum=%.2f"), b ? 1 : 0, ArenaSpawnMul()); Drain(); }
		if (ArenaStep == 2 && D == 75) { Money += 10000000.f; const bool b = BuyItem(TEXT("gen4")); UE_LOG(LogTemp, Display, TEXT("JR_ARENA   beli gen4=%d tarifPS=%d"), b ? 1 : 0, FairFor(EJRUnitType::PS)); }
		Stats.Paid = 40; Stats.Trips = FMath::RandBool() ? 1 : 0;
		ReportLines.Reset();
		ArenaEndDay();
		Drain();
		for (const FString& L : ReportLines) UE_LOG(LogTemp, Display, TEXT("JR_ARENA   laporan: %s"), *L);
		if (D % 7 == 0 || D < 70)
		{
			TArray<FString> Lines; ArenaInfoLines(Lines);
			UE_LOG(LogTemp, Display, TEXT("JR_ARENA hari=%d step=%d lokasi=%s spawn=%.2f tim=%d tingkat=%d menang=%d piala=%d sponsor=%d kas=%.0f info=[%s]"),
				Day, ArenaStep, *LocationName(), ArenaSpawnMul(), TeamName.Num(), LeagueTier, LeagueWins, Trophies, SponsorId, Money, *FString::Join(Lines, TEXT(" | ")));
		}
		if (LeagueTier >= 3) break;
	}
	UE_LOG(LogTemp, Display, TEXT("JR_ARENA_DONE hari=%d tingkat=%d endings=%d"), Day, LeagueTier, SeenEndings);
}

/* ---------- Set panggung Arena di lantai 2 ---------- */
// Dibangun dari bentuk dasar (belum ada model Blender khusus): panggung, layar besar, kamera siaran,
// lampu sorot, spanduk sponsor, lemari piala (jumlah = Trophies) dan lemari kaset legendaris (KasetMask).

void AJRGameMode::TickArenaSet()
{
	using namespace JRBlockout;
	const bool bShow = ArenaStep >= 2 && Era >= 3 && PromoId == 0;
	static const bool bShotTest = FParse::Param(FCommandLine::Get(), TEXT("jrarena"));
	const bool bCrowd = LastCrowd > 0 && (Day % 7 == 6 || Day % 7 == 0 || bShotTest);	// akhir pekan: tribun penuh penonton
	const int32 Key = bShow ? (int32)(HashCombine(GetTypeHash(LastScore), Trophies * 1000 + FMath::CountBits(KasetMask) * 10 + (SponsorId + 1) + (bCrowd ? 7919 : 0)) & 0x7fffffff) : -1;
	if (Key == ArenaSetKey && (ArenaSet.IsValid() || !bShow)) return;
	ArenaSetKey = Key;
	if (AActor* Old = ArenaSet.Get()) Old->Destroy();
	ArenaSet.Reset();
	if (!bShow) return;

	FActorSpawnParameters SP;
	SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor* A = GetWorld()->SpawnActor<AActor>(AActor::StaticClass(), FTransform::Identity, SP);
	if (!A) return;
	USceneComponent* Root = NewObject<USceneComponent>(A, TEXT("ArenaRoot"));
	A->SetRootComponent(Root);
	Root->RegisterComponent();
	ArenaSet = A;

	const FJRLayout& L = Layout();
	const float HX = L.HalfX, HY = L.HalfY, FH = L.FloorH;
	auto Text = [&](const FString& S, const FVector& Pos, float Yaw, float Size, const FColor& Col)
	{
		UTextRenderComponent* T = NewObject<UTextRenderComponent>(A);
		T->SetupAttachment(Root);
		T->SetRelativeLocation(Pos);
		T->SetRelativeRotation(FRotator(0, Yaw, 0));
		T->SetWorldSize(Size);
		T->RegisterComponent();
		SetLabel(T, S, Col);
	};

	// Latar arena lantai 2: dinding panel gelap biru-arang dengan lis neon, lantai abu gelap bergaris
	// (menutupi cat ungu & karpet marun Game Center, hanya di lantai 2).
	{
		const float Top = FH + 350.f, WH = Top - FH;
		const FLinearColor Panel = Hex(0x171b26), Lower = Hex(0x0e1117), Cyan = Hex(0x29d3ff), Pink = Hex(0xff3cc8);
		struct FW { FVector Size; FVector Pos; bool bAlongY; };
		const FW Walls[] = {
			{ FVector(1, 2 * HY, WH), FVector(-HX + 2.f, 0, FH + WH / 2), true },		// depan
			{ FVector(1, 2 * HY, WH), FVector(HX - 2.f, 0, FH + WH / 2), true },		// belakang
			{ FVector(2 * HX, 1, WH), FVector(0, HY - 2.f, FH + WH / 2), false },		// kanan
			{ FVector(2 * HX, 1, WH), FVector(0, -HY + 2.f, FH + WH / 2), false },		// kiri
		};
		for (const FW& W : Walls)
		{
			AddPart(A, Root, EShape::Cube, W.Size, W.Pos, Panel, false);
			const FVector In = W.bAlongY ? FVector(W.Pos.X < 0 ? 1.f : -1.f, 0, 0) : FVector(0, W.Pos.Y < 0 ? 1.f : -1.f, 0);
			const FVector Len = W.bAlongY ? FVector(2, 2 * HY, 0) : FVector(2 * HX, 2, 0);
			AddPart(A, Root, EShape::Cube, Len + FVector(0, 0, 110), FVector(W.Pos.X, W.Pos.Y, FH + 55.f) + In, Lower, false);		// panel bawah
			AddPart(A, Root, EShape::Cube, Len + FVector(0, 0, 4), FVector(W.Pos.X, W.Pos.Y, FH + 112.f) + In * 1.5f, Cyan, false);	// lis neon cyan
			AddPart(A, Root, EShape::Cube, Len + FVector(0, 0, 4), FVector(W.Pos.X, W.Pos.Y, Top - 30.f) + In * 1.5f, Pink, false);	// lis neon pink
			// Garis vertikal tipis tiap 3 m (motif panel akustik)
			const float Span = W.bAlongY ? HY : HX;
			for (float T = -Span + 300.f; T < Span; T += 300.f)
			{
				const FVector P = W.bAlongY ? FVector(W.Pos.X, T, FH + 230.f) : FVector(T, W.Pos.Y, FH + 230.f);
				AddPart(A, Root, EShape::Cube, W.bAlongY ? FVector(2, 4, 230) : FVector(4, 2, 230), P + In * 1.5f, Hex(0x262c3b), false);
			}
		}
		// Lantai lantai 2 (tidak menutup lubang tangga)
		const float SY0 = -HY, SY1 = -HY + L.StairW, SX0 = L.StairX0, SX1 = L.StairX1;
		const FLinearColor Floor = Hex(0x2a2e38), Grid = Hex(0x1c1f27);
		auto FloorPart = [&](float X0, float X1, float Y0, float Y1)
		{
			AddPart(A, Root, EShape::Cube, FVector(X1 - X0, Y1 - Y0, 1), FVector((X0 + X1) / 2, (Y0 + Y1) / 2, FH + 0.6f), Floor, false);
		};
		FloorPart(-HX, HX, SY1, HY);
		FloorPart(-HX, SX0, SY0, SY1);
		FloorPart(SX1, HX, SY0, SY1);
		for (float X = -HX + 100.f; X < HX; X += 100.f) AddPart(A, Root, EShape::Cube, FVector(2, 2 * HY - L.StairW, 1), FVector(X, (SY1 + HY) / 2, FH + 1.2f), Grid, false);
		for (float Y = SY1 + 100.f; Y < HY; Y += 100.f) AddPart(A, Root, EShape::Cube, FVector(2 * HX, 2, 1), FVector(0, Y, FH + 1.2f), Grid, false);
	}

	// Panggung di dinding depan lantai 2 (menghadap ke dalam, +X). Model dari Tools/blender_arena_props.py.
	const float SY = 100.f, StageX0 = -HX + 60.f, StageD = 240.f, StageTop = FH + 40.f;
	const float SX = StageX0 + StageD / 2.f;
	AddPart(A, Root, EShape::Cube, FVector(StageD, 640, 40), FVector(SX, SY, FH + 20.f), Hex(0x1b1d24));
	AddPart(A, Root, EShape::Cube, FVector(4, 642, 5), FVector(StageX0 + StageD, SY, FH + 37.f), Hex(0x29d3ff), false);	// lis lampu tepi panggung
	AddProp(A, Root, TEXT("SM_Truss_Panggung"), FVector(-HX + 32.f, SY, FH), 0.f, false);
	// Layar besar di dalam rangka truss
	AddPart(A, Root, EShape::Cube, FVector(8, 470, 210), FVector(-HX + 32.f, SY, FH + 160.f), Hex(0x0e0f13), false);
	AddPart(A, Root, EShape::Cube, FVector(3, 452, 192), FVector(-HX + 37.f, SY, FH + 160.f), Hex(0x2a3a8f), false);
	Text(JRT(TEXT("ARENA ESPORTS")), FVector(-HX + 42.f, SY, FH + 238.f), 0.f, 40.f, FColor(255, 214, 80));
	Text(LastScore.IsEmpty() ? RentalName : LastScore, FVector(-HX + 42.f, SY, FH + 192.f), 0.f, LastScore.IsEmpty() ? 28.f : 24.f, FColor(240, 240, 255));	// skor laga terakhir (di atas monitor panggung)
	// Dua meja tanding: monitor menghadap pemain (ke arah layar), kursi gaming menghadap monitor
	for (float Y : { SY - 165.f, SY + 165.f })
	{
		AddProp(A, Root, TEXT("SM_Meja_Gaming"), FVector(SX + 50.f, Y, StageTop), 180.f, false);
		for (float DY : { -42.f, 0.f, 42.f })
		{
			AddProp(A, Root, TEXT("SM_Monitor_Gaming"), FVector(SX + 62.f, Y + DY, StageTop + 75.f), 180.f, false);
			AddProp(A, Root, TEXT("SM_Kursi_Gaming"), FVector(SX - 15.f, Y + DY, StageTop), 0.f, false);
		}
	}
	// Speaker di kiri-kanan panggung, lampu sorot di atas truss
	for (float Y : { SY - 340.f, SY + 340.f })
	{
		AddProp(A, Root, TEXT("SM_Speaker_Panggung"), FVector(-HX + 90.f, Y, FH), 0.f, false);
		AddProp(A, Root, TEXT("SM_Speaker_Panggung"), FVector(-HX + 90.f, Y, FH + 72.f), 0.f, false);
	}
	// Kamera siaran di tripod, menghadap panggung
	const FVector Cam(SX + 420.f, SY + 260.f, FH);
	AddProp(A, Root, TEXT("SM_Kamera_Siaran"), Cam, 180.f, false);
	Text(JRT(TEXT("LIVE")), Cam + FVector(-10, 0, 190), 180.f, 16.f, FColor(255, 70, 70));
	// Lampu sorot moving-head di atas balok truss + cahaya berwarna ke panggung
	const FLinearColor SpotCol[] = { FLinearColor(1.f, 0.25f, 0.8f), FLinearColor(0.2f, 0.7f, 1.f) };
	for (int32 i = 0; i < 2; ++i)
	{
		const FVector P(-HX + 32.f, SY + (i ? 180.f : -180.f), FH + 302.f);
		AddProp(A, Root, TEXT("SM_Lampu_Sorot"), P, 0.f, false);
		USpotLightComponent* S = NewObject<USpotLightComponent>(A);
		S->SetupAttachment(Root);
		S->SetRelativeLocation(P + FVector(20, 0, 30));
		S->SetRelativeRotation((FVector(SX + 40.f, SY, StageTop) - (P + FVector(20, 0, 30))).Rotation());
		S->SetMobility(EComponentMobility::Movable);
		S->SetLightColor(SpotCol[i]);
		S->SetIntensityUnits(ELightUnits::Candelas);
		S->SetIntensity(60.f);
		S->SetOuterConeAngle(30.f);
		S->SetAttenuationRadius(900.f);
		S->SetCastShadows(false);
		S->RegisterComponent();
	}
	// Spanduk sponsor di depan panggung
	if (SponsorId >= 0)
	{
		const TCHAR* Names[] = { TEXT("MINUMAN SEGAR JAYA"), TEXT("TOKO HP SINAR TERANG"), TEXT("KERUPUK RENYAH BU TINI") };	// JRNOWRAP merek fiktif
		AddPart(A, Root, EShape::Cube, FVector(4, 420, 34), FVector(StageX0 + StageD + 3.f, SY, FH + 19.f), Hex(0xf2f2f2), false);
		Text(Names[FMath::Clamp(SponsorId, 0, 2)], FVector(StageX0 + StageD + 7.f, SY, FH + 19.f), 0.f, 20.f, FColor(200, 30, 30));
	}

	// Tribun penonton di sisi kiri (-Y), menghadap panggung; terisi penonton di akhir pekan
	{
		const float X0 = -760.f, X1 = -260.f;
		const float RowY[] = { -860.f, -920.f, -980.f };
		for (int32 r = 0; r < 3; ++r)
		{
			const float H = 30.f * (r + 1);
			AddPart(A, Root, EShape::Cube, FVector(X1 - X0, 60, H), FVector((X0 + X1) / 2, RowY[r], FH + H / 2), r % 2 ? Hex(0x2b2f3a) : Hex(0x353a47));
			AddPart(A, Root, EShape::Cube, FVector(X1 - X0, 2, 3), FVector((X0 + X1) / 2, RowY[r] + 31.f, FH + H - 1.f), Hex(0x29d3ff), false);
		}
		if (bCrowd)
		{
			// Penonton = karakter pelanggan yang duduk (animasi A_Duduk_Bangku), maks. 24 agar ringan di HP
			static const TCHAR* Meshes[] = { TEXT("SK_Anak_SMA"), TEXT("SK_Bocil"), TEXT("SK_Gamer"), TEXT("SK_Mahasiswa"), TEXT("SK_Kantoran"), TEXT("SK_Bapak"), TEXT("SK_Gamer") };	// Emak membawa sapu: tidak ikut menonton
			UAnimSequence* Sit = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Characters/Animations/A_Duduk_Bangku.A_Duduk_Bangku"));
			const int32 Seats = FMath::Clamp(LastCrowd / 5, 6, 24);
			const int32 PerRow = (Seats + 2) / 3;
			FRandomStream Rs(Day * 31 + LastCrowd);
			for (int32 k = 0; k < Seats; ++k)
			{
				const int32 r = k % 3;
				const float X = X0 + 40.f + (k / 3) * ((X1 - X0 - 80.f) / FMath::Max(1, PerRow - 1)) + Rs.FRandRange(-6.f, 6.f);
				const float Top = FH + 30.f * (r + 1);
				const TCHAR* MN = Meshes[Rs.RandRange(0, 6)];
				USkeletalMesh* Mesh = LoadObject<USkeletalMesh>(nullptr, *FString::Printf(TEXT("/Game/Characters/%s.%s"), MN, MN));
				USkeletalMeshComponent* M = NewObject<USkeletalMeshComponent>(A);
				M->SetupAttachment(Root);
				M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				M->SetCastShadow(false);
				M->SetRelativeLocation(FVector(X, RowY[r] + 22.f, Top - 45.f));	// duduk di tepi baris, kaki menjuntai ke baris depan
				M->SetRelativeRotation(FRotator(0.f, 0.f, 0.f));	// model Blender menghadap +Y = ke arah panggung
				M->SetRelativeScale3D(FVector(Rs.FRandRange(0.94f, 1.04f)));
				M->SetAnimationMode(EAnimationMode::AnimationSingleNode);
				M->RegisterComponent();
				if (Mesh) M->SetSkeletalMesh(Mesh);
				if (Sit)
				{
					M->PlayAnimation(Sit, true);
					M->SetPlayRate(Rs.FRandRange(0.85f, 1.15f));
					M->SetPosition(Rs.FRandRange(0.f, Sit->GetPlayLength()));
				}
			}
		}
	}

	// Lemari pajang piala & kaset di dinding kanan (+Y), menghadap ke dalam (-Y)
	const float CabY = HY - 26.f;
	const float ShelfZ[] = { 60.f + 1.25f, 110.f + 1.25f, 160.f + 1.25f };	// permukaan rak (cm dari lantai lantai 2)
	AddProp(A, Root, TEXT("SM_Lemari_Pajang"), FVector(-500.f, CabY, FH), -90.f, false);
	Text(JRT(TEXT("PIALA")), FVector(-500.f, CabY - 30.f, FH + 215.f), -90.f, 20.f, FColor(255, 214, 80));
	for (int32 i = 0; i < FMath::Min(Trophies, 9); ++i)
	{
		AddProp(A, Root, TEXT("SM_Piala"), FVector(-560.f + (i % 3) * 60.f, CabY - 4.f, FH + ShelfZ[i / 3]), -90.f, false);
	}
	AddProp(A, Root, TEXT("SM_Lemari_Pajang"), FVector(-250.f, CabY, FH), -90.f, false);
	Text(JRT(TEXT("KASET LEGENDARIS")), FVector(-250.f, CabY - 30.f, FH + 215.f), -90.f, 20.f, FColor(255, 214, 80));
	for (int32 i = 0, n = 0; i < NumKaset(); ++i)
	{
		if (!(KasetMask & (1 << i))) continue;
		AddProp(A, Root, TEXT("SM_Kaset_Emas"), FVector(-310.f + (n % 4) * 40.f, CabY - 4.f, FH + ShelfZ[n / 4]), -90.f, false);
		++n;
	}
}

/* ---------- HP > Tim: lepas pemain, latihan intensif, hari santai ---------- */

void AJRGameMode::ReleasePlayer(int32 i)
{
	SyncTeamArrays();
	if (!TeamName.IsValidIndex(i)) return;
	AddToast(JRPrintf(JRT(TEXT("%s keluar dari tim. Slot roster terbuka untuk pemain baru.")), *PlayerName(TeamName[i])), Info);
	TeamName.RemoveAt(i); TeamSkill.RemoveAt(i); TeamMorale.RemoveAt(i); TeamWage.RemoveAt(i); TeamSpec.RemoveAt(i); TeamFatigue.RemoveAt(i);
	ArenaOfferDay = FMath::Min(ArenaOfferDay, Day - 1);	// calon baru segera datang
}

bool AJRGameMode::TrainTeam(bool bIntense)
{
	SyncTeamArrays();
	if (TrainDay == Day || TeamName.Num() == 0) return false;
	const float Cost = bIntense ? 200000.f : 100000.f;
	if (Money < Cost) return false;
	Money -= Cost; Stats.Stock += Cost;
	TrainDay = Day;
	for (int32 i = 0; i < TeamName.Num(); ++i)
	{
		if (bIntense) { TeamSkill[i] = FMath::Min(100.f, TeamSkill[i] + 1.5f); TeamFatigue[i] = FMath::Min(100.f, TeamFatigue[i] + 20.f); }
		else { TeamFatigue[i] = FMath::Max(0.f, TeamFatigue[i] - 30.f); TeamMorale[i] = FMath::Min(100.f, TeamMorale[i] + 10.f); }
	}
	AddToast(bIntense ? FString(JRT(TEXT("Latihan intensif! Kemampuan tim naik, tapi pemain kelelahan."))) : FString(JRT(TEXT("Hari santai: tim nobar dan makan bareng. Lelah turun, semangat naik."))), Good);
	return true;
}
