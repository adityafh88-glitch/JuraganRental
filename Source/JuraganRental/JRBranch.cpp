// Cabang di kota lain: setelah Arena Esports berdiri, juragan membuka rental di Jogja (kos mahasiswa),
// Bandung (mal) dan Surabaya (kampung padat). Cabang dijalankan manajer (kemampuan, kejujuran, gaji);
// setoran dihitung otomatis tiap tutup toko, masalah & peluang datang sebagai pesan WA yang harus diputuskan.
// Semua cabang berlevel 3 dan dicintai warga membuka ending "Juragan Nusantara".

#include "JRGameMode.h"
#include "JRLang.h"
#include "Misc/CommandLine.h"

#include "JRSound.h"

namespace JRLocal_Branch
{
	const FLinearColor Good(0.36f, 0.79f, 0.54f);
	const FLinearColor Bad(0.94f, 0.42f, 0.36f);
	const FLinearColor Info(0.37f, 0.70f, 1.f);
	struct FCity { int32 Price; int32 Upgrade; float Rent; float Cust; float Ticket; };
	// Harga buka, harga tambah lantai, sewa/hari per lantai, pelanggan/hari per lantai, rata-rata belanja per pelanggan
	const FCity Cities[3] = {
		{ 30000000, 15000000, 300000.f, 100.f, 9000.f },		// Jogja: murah, mahasiswa
		{ 60000000, 30000000, 900000.f, 80.f, 20000.f },		// Bandung: mal, royal tapi sewa mahal
		{ 40000000, 20000000, 400000.f, 120.f, 8000.f },		// Surabaya: kampung padat, bocil
	};
	constexpr int32 MaxLevel = 3;
	constexpr int32 NumMgrNames = 12;
	constexpr int32 EndNusantara = 512;	// bit SeenEndings
	constexpr float VisitCost = 250000.f;
}
using namespace JRLocal_Branch;

void AJRGameMode::EnsureBranchArrays()
{
	auto Fit = [](auto& A, auto V) { while (A.Num() < NumBranches) A.Add(V); };
	Fit(BrLevel, 0); Fit(BrRep, 50.f); Fit(BrMgrName, 0); Fit(BrMgrSkill, 50.f); Fit(BrMgrHonest, 80.f);
	Fit(BrMgrWage, 0); Fit(BrProblem, -1); Fit(BrDays, 0); Fit(BrLastNet, 0.f); Fit(BrStolen, 0.f);
}

FString AJRGameMode::BranchName(int32 i)
{
	return i == 0 ? FString(JRT(TEXT("Jogja"))) : i == 1 ? FString(JRT(TEXT("Bandung"))) : FString(JRT(TEXT("Surabaya")));
}

FString AJRGameMode::ManagerName(int32 i)
{
	static const TCHAR* Names[NumMgrNames] = {
		TEXT("Mas Danang"), TEXT("Mbak Laras"), TEXT("Kang Asep"), TEXT("Teh Neng"), TEXT("Cak Rudi"), TEXT("Ning Ayu"),	// JRNOWRAP
		TEXT("Bang Hendra"), TEXT("Mbak Tari"), TEXT("Mas Yoga"), TEXT("Kang Dedi"), TEXT("Cak Imam"), TEXT("Mbak Fitri"),	// JRNOWRAP
	};
	return Names[FMath::Clamp(i, 0, NumMgrNames - 1)];
}

int32 AJRGameMode::OpenBranches() const
{
	int32 N = 0;
	for (int32 L : BrLevel) if (L > 0) ++N;
	return N;
}

/* ---------- Manajer ---------- */

void AJRGameMode::BranchHire(int32 i)
{
	EnsureBranchArrays();
	// Tiga calon: kemampuan terlihat, kejujuran hanya tersirat dari "kesan" (bisa menipu)
	TArray<FString> Labels;
	TArray<TFunction<void()>> Actions;
	// Nama calon unik dan tidak sama dengan manajer cabang lain
	TArray<int32> Pool;
	for (int32 n = 0; n < NumMgrNames; ++n)
	{
		bool bUsed = false;
		for (int32 b = 0; b < NumBranches; ++b) if (b != i && BrLevel[b] > 0 && BrMgrName[b] == n) bUsed = true;
		if (!bUsed) Pool.Add(n);
	}
	for (int32 k = 0; k < 3; ++k)
	{
		const int32 Who = Pool.Num() > 0 ? Pool[FMath::RandRange(0, Pool.Num() - 1)] : FMath::RandRange(0, NumMgrNames - 1);
		Pool.Remove(Who);
		const float Skill = FMath::FRandRange(35.f, 85.f);
		const float Honest = FMath::FRandRange(40.f, 98.f);
		const int32 Wage = FMath::RoundToInt((100000.f + Skill * 1500.f) / 10000.f) * 10000;
		const float Seen = Honest + FMath::FRandRange(-20.f, 20.f);
		const FString Kesan = Seen >= 80.f ? FString(JRT(TEXT("terlihat jujur"))) : Seen >= 60.f ? FString(JRT(TEXT("cukup meyakinkan"))) : FString(JRT(TEXT("agak licin")));
		Labels.Add(JRPrintf(JRT(TEXT("%s: kemampuan %d, gaji %s/hari, %s")), *ManagerName(Who), FMath::RoundToInt(Skill), *JRFormatRp(Wage), *Kesan));
		Actions.Add([this, i, Who, Skill, Honest, Wage]()
		{
			BrMgrName[i] = Who; BrMgrSkill[i] = Skill; BrMgrHonest[i] = Honest; BrMgrWage[i] = Wage; BrStolen[i] = 0.f;
			AddToast(JRPrintf(JRT(TEXT("%s resmi jadi manajer cabang %s.")), *ManagerName(Who), *BranchName(i)), Good);
		});
	}
	PushChoice(JRPrintf(JRT(TEXT("Pilih manajer cabang %s")), *BranchName(i)),
		JRT(TEXT("Tiga orang melamar lewat WA. Manajer yang pintar membuat cabang ramai; yang jujur membuat setoran utuh.")),
		MoveTemp(Labels), MoveTemp(Actions), true);
}

/* ---------- Pagi hari: tawaran & kabar WA ---------- */

void AJRGameMode::BranchMorning()
{
	if (PromoId > 0 || bBalance || Choices.Num() > 0) return;
	EnsureBranchArrays();

	// Tawaran pertama: seminggu setelah Arena Esports berdiri
	if (BranchStep == 0 && ArenaStep >= 2 && Day >= ArenaDay + 7)
	{
		BranchStep = 1;
		PushChoice(JRT(TEXT("Kabar dari kota lain")),
			JRT(TEXT("WA dari teman lama: \"Juragan! Nama rentalmu sampai ke Jogja, Bandung, Surabaya. Banyak yang tanya: kapan buka cabang di sini?\"")),
			{ JRT(TEXT("\"Saatnya jadi juragan antarkota!\"")) },
			{ [this]() { AddToast(JRT(TEXT("Buka cabang lewat HP > Toko. Tiap cabang butuh manajer.")), Info); } });
		return;
	}
	if (OpenBranches() == 0) return;

	// Satu kabar WA paling banyak per pagi: masalah yang belum beres diingatkan, selain itu kejadian acak
	TArray<int32> Open;
	for (int32 i = 0; i < NumBranches; ++i) if (BrLevel[i] > 0) Open.Add(i);
	for (int32 i : Open)
	{
		if (BrProblem[i] >= 0 && FMath::FRand() < 0.5f) { BranchEvent(i); return; }
	}
	if (FMath::FRand() < 0.4f) BranchEvent(Open[FMath::RandRange(0, Open.Num() - 1)]);
}

void AJRGameMode::BranchEvent(int32 i)
{
	auto Pay = [this](float A) { Money -= A; Stats.Stock += A; };
	const FString City = BranchName(i);
	const FString Mgr = ManagerName(BrMgrName[i]);
	const int32 L = BrLevel[i];
	JRSound::Play2D(this, TEXT("SFX_Notif"), 0.6f);

	// Masalah yang belum beres: listrik / unit rusak / banjir
	if (BrProblem[i] >= 0)
	{
		const float Fix = 300000.f * L;
		const FString What = BrProblem[i] == 0 ? FString(JRT(TEXT("MCB sering turun"))) : BrProblem[i] == 1 ? FString(JRT(TEXT("beberapa unit rusak"))) : FString(JRT(TEXT("lantai masih basah sisa banjir")));
		PushChoice(JRPrintf(JRT(TEXT("WA dari %s (%s)")), *Mgr, *City),
			JRPrintf(JRT(TEXT("\"Bos, di cabang %s %s. Pelanggan banyak yang pulang. Gimana?\"")), *City, *What),
			{ JRPrintf(JRT(TEXT("Panggil teknisi (%s)")), *JRFormatRp(Fix)), JRPrintf(JRT(TEXT("Datang langsung (ongkos %s)")), *JRFormatRp(VisitCost)), JRT(TEXT("\"Coba atasi sendiri dulu\"")) },
			{ [this, i, Pay, Fix]() { Pay(Fix); BrProblem[i] = -1; AddToast(JRT(TEXT("Teknisi datang. Cabang normal lagi.")), Good); },
			  [this, i, Pay]() { Pay(VisitCost); BrProblem[i] = -1; BrRep[i] = FMath::Min(100.f, BrRep[i] + 4.f); BrMgrSkill[i] = FMath::Min(100.f, BrMgrSkill[i] + 3.f); AddToast(JRT(TEXT("Kamu turun tangan langsung. Masalah beres, pelanggan cabang terkesan.")), Good); },
			  [this, i]()
			  {
				  if (FMath::FRand() * 100.f < BrMgrSkill[i]) { BrProblem[i] = -1; AddToast(JRT(TEXT("Manajermu berhasil membereskannya sendiri!")), Good); }
				  else AddToast(JRT(TEXT("Belum berhasil. Setoran cabang masih seret.")), Bad);
			  } });
		return;
	}

	// Audit: uang yang diambil manajer mulai terasa
	if (BrStolen[i] > 500000.f && FMath::FRand() < 0.5f)
	{
		PushChoice(JRPrintf(JRT(TEXT("Kas cabang %s janggal")), *City),
			JRT(TEXT("Setoran cabang tidak sesuai dengan jumlah pelanggan di buku billing. Ada yang tidak beres.")),
			{ JRPrintf(JRT(TEXT("Datang & periksa buku kas (ongkos %s)")), *JRFormatRp(VisitCost)), JRT(TEXT("Percaya saja")) },
			{ [this, i, Pay, City, Mgr]()
			  {
				  Pay(VisitCost);
				  const float S = BrStolen[i];
				  PushChoice(JRT(TEXT("Ketahuan!")),
					  JRPrintf(JRT(TEXT("%s mengaku mengambil %s dari kas cabang %s.")), *Mgr, *JRFormatRp(S), *City),
					  { JRT(TEXT("Pecat dan cari manajer baru")), JRT(TEXT("Tegur, minta kembalikan separuh")) },
					  { [this, i]() { BrStolen[i] = 0.f; BranchHire(i); },
					    [this, i, S]() { Money += S * 0.5f; BrStolen[i] = 0.f; BrMgrHonest[i] = FMath::Min(98.f, BrMgrHonest[i] + 20.f); AddToast(JRT(TEXT("Ia berjanji tidak mengulangi. Semoga...")), Info); } });
			  },
			  []() {} });
		return;
	}

	// Manajer berprestasi minta naik gaji
	if (BrMgrSkill[i] >= 75.f && FMath::FRand() < 0.25f)
	{
		const int32 NewWage = FMath::RoundToInt(BrMgrWage[i] * 1.3f / 10000.f) * 10000;
		PushChoice(JRPrintf(JRT(TEXT("WA dari %s (%s)")), *Mgr, *City),
			JRPrintf(JRT(TEXT("\"Bos, cabang lagi ramai-ramainya. Boleh gaji saya naik jadi %s per hari?\"")), *JRFormatRp(NewWage)),
			{ JRT(TEXT("Setuju")), JRT(TEXT("Tolak")) },
			{ [this, i, NewWage]() { BrMgrWage[i] = NewWage; BrMgrHonest[i] = FMath::Min(98.f, BrMgrHonest[i] + 8.f); AddToast(JRT(TEXT("Manajer makin semangat.")), Good); },
			  [this, i]()
			  {
				  if (FMath::RandBool()) { AddToast(JRPrintf(JRT(TEXT("%s mengundurkan diri. Cabang butuh manajer baru!")), *ManagerName(BrMgrName[i])), Bad); BranchHire(i); }
				  else { BrMgrHonest[i] = FMath::Max(20.f, BrMgrHonest[i] - 12.f); AddToast(JRT(TEXT("Manajer kecewa, tapi tetap bekerja.")), Info); }
			  } });
		return;
	}

	// Masalah baru muncul
	if (FMath::FRand() < 0.3f)
	{
		BrProblem[i] = i == 2 && FMath::RandBool() ? 2 : FMath::RandRange(0, 1);
		AddToast(JRPrintf(JRT(TEXT("WA dari cabang %s: ada masalah, setoran turun sampai dibereskan.")), *City), Bad);
		return;
	}

	// Kejadian khas kota
	if (i == 0)
	{
		if (FMath::RandBool())
			PushChoice(JRT(TEXT("Akhir bulan di Jogja")),
				JRT(TEXT("\"Bos, anak-anak kos minta main dulu bayar pas kiriman orang tua datang. Boleh pakai buku utang?\"")),
				{ JRT(TEXT("Boleh, catat di buku utang")), JRT(TEXT("Harus bayar tunai")) },
				{ [this, i, Pay]() { Pay(200000.f); BrRep[i] = FMath::Min(100.f, BrRep[i] + 5.f); AddToast(JRT(TEXT("Mahasiswa terharu. Cabang Jogja jadi tempat nongkrong favorit.")), Good); },
				  [this, i]() { BrRep[i] = FMath::Max(0.f, BrRep[i] - 3.f); AddToast(JRT(TEXT("Sebagian mahasiswa pindah ke warnet lain.")), Bad); } });
		else
			PushChoice(JRT(TEXT("Turnamen kampus")),
				JRT(TEXT("BEM kampus ingin menyewa seluruh cabang Jogja semalam untuk turnamen antar fakultas.")),
				{ JRT(TEXT("Terima (+Rp 1.000.000)")), JRT(TEXT("Tolak, pelanggan tetap jangan diusir")) },
				{ [this, i]() { Money += 1000000.f; Stats.Side += 1000000.f; BrRep[i] = FMath::Min(100.f, BrRep[i] + 3.f); AddToast(JRT(TEXT("Turnamen kampus meriah! Nama cabangmu disebut di grup angkatan.")), Good); },
				  [this, i]() { BrRep[i] = FMath::Min(100.f, BrRep[i] + 1.f); } });
	}
	else if (i == 1)
	{
		if (FMath::RandBool())
			PushChoice(JRT(TEXT("Pengelola mal")),
				JRT(TEXT("Pengelola mal Bandung mengirim surat: biaya servis bulan ini naik Rp 2.000.000.")),
				{ JRT(TEXT("Bayar")), JRT(TEXT("Coba negosiasi")) },
				{ [this, Pay]() { Pay(2000000.f); AddToast(JRT(TEXT("Dibayar. Pengelola mal senang.")), Info); },
				  [this, i, Pay]()
				  {
					  if (FMath::RandBool()) AddToast(JRT(TEXT("Negosiasi berhasil! Biaya tidak jadi naik.")), Good);
					  else { Pay(3000000.f); BrRep[i] = FMath::Max(0.f, BrRep[i] - 2.f); AddToast(JRT(TEXT("Negosiasi gagal, malah kena denda keterlambatan.")), Bad); }
				  } });
		else
			PushChoice(JRT(TEXT("Event akhir pekan di mal")),
				JRT(TEXT("Mal mengadakan pameran game. Booth di atrium bisa disewa Rp 1.500.000 untuk promosi cabang.")),
				{ JRT(TEXT("Sewa booth")), JRT(TEXT("Lewati")) },
				{ [this, i, Pay]() { Pay(1500000.f); BrRep[i] = FMath::Min(100.f, BrRep[i] + 8.f); AddToast(JRT(TEXT("Booth ramai! Cabang Bandung makin dikenal.")), Good); },
				  []() {} });
	}
	else
	{
		if (FMath::RandBool())
			PushChoice(JRT(TEXT("Emak-emak Surabaya")),
				JRT(TEXT("Rombongan emak-emak datang ke cabang Surabaya: \"Anak saya bolos sekolah gara-gara main di sini!\"")),
				{ JRT(TEXT("Larang anak berseragam main di jam sekolah")), JRT(TEXT("\"Bukan urusan rental, Bu\"")) },
				{ [this, i]() { BrRep[i] = FMath::Min(100.f, BrRep[i] + 6.f); AddToast(JRT(TEXT("Emak-emak lega. Kampung makin percaya pada cabangmu.")), Good); },
				  [this, i]() { BrRep[i] = FMath::Max(0.f, BrRep[i] - 8.f); AddToast(JRT(TEXT("Kabar cabang \"tempat bolos\" menyebar. Reputasi cabang turun.")), Bad); } });
		else
			PushChoice(JRT(TEXT("Sumbangan 17-an")),
				JRT(TEXT("Pak RW Surabaya minta sumbangan Rp 500.000 untuk lomba tujuh belasan. Cabangmu bisa jadi tempat lomba main PS.")),
				{ JRT(TEXT("Sumbang & jadi tuan rumah lomba")), JRT(TEXT("Sumbang seadanya")) },
				{ [this, i, Pay]() { Pay(500000.f); BrRep[i] = FMath::Min(100.f, BrRep[i] + 7.f); AddToast(JRT(TEXT("Lomba PS 17-an seru! Cabang Surabaya jadi kebanggaan kampung.")), Good); },
				  [this, i, Pay]() { Pay(100000.f); BrRep[i] = FMath::Min(100.f, BrRep[i] + 1.f); } });
	}
}

/* ---------- Tutup toko: setoran cabang ---------- */

void AJRGameMode::BranchEndDay()
{
	if (PromoId > 0) return;
	EnsureBranchArrays();
	float Total = 0.f;
	for (int32 i = 0; i < NumBranches; ++i)
	{
		const int32 L = BrLevel[i];
		if (L <= 0) continue;
		++BrDays[i];
		const FCity& C = Cities[i];
		const bool bFlood = BrProblem[i] == 2;
		float Cust = C.Cust * L * (0.5f + BrRep[i] / 100.f) * (0.7f + 0.6f * BrMgrSkill[i] / 100.f) * FMath::FRandRange(0.85f, 1.15f);
		if (BrProblem[i] >= 0) Cust *= bFlood ? 0.2f : 0.5f;
		const float Revenue = Cust * C.Ticket;
		const float Stolen = Revenue * (1.f - BrMgrHonest[i] / 100.f) * 0.25f;
		const float Cost = C.Rent * (0.4f + 0.6f * L) + BrMgrWage[i];
		const float Net = Revenue - Stolen - Cost;
		BrStolen[i] += Stolen;
		BrLastNet[i] = Net;
		Money += Net;
		Total += Net;
		// Reputasi cabang: naik pelan bila tanpa masalah, turun saat bermasalah
		BrRep[i] = FMath::Clamp(BrRep[i] + (BrProblem[i] >= 0 ? -2.f : 0.6f) + (BrMgrSkill[i] - 60.f) / 100.f, 0.f, 100.f);
		if (bFlood && FMath::RandBool()) BrProblem[i] = -1;	// air surut sendiri
		ReportLines.Add(JRPrintf(JRT(TEXT("Cabang %s: %d pelanggan, setoran %s")), *BranchName(i), FMath::RoundToInt(Cust), *JRFormatRp(Net)));
	}
	if (OpenBranches() >= 2) ReportLines.Add(JRPrintf(JRT(TEXT("Total setoran semua cabang: %s")), *JRFormatRp(Total)));

	bool bAll = OpenBranches() == NumBranches;
	for (int32 i = 0; i < NumBranches; ++i) if (BrLevel[i] < MaxLevel || BrRep[i] < 80.f) bAll = false;
	if (bAll && !(SeenEndings & EndNusantara))
	{
		SeenEndings |= EndNusantara;
		UnlockEnding(TEXT("nusantara"), JRT(TEXT("Jogja, Bandung, Surabaya: di tiga kota, anak-anak menyebut nama rentalmu. Dari garasi sempit di kampung, kamu kini Juragan Nusantara.")));
	}
}

/* ---------- Toko: buka & kembangkan cabang ---------- */

void AJRGameMode::AddBranchItems(TArray<FJRShopItem>& Out) const
{
	if (BranchStep < 1) return;
	for (int32 i = 0; i < NumBranches; ++i)
	{
		const int32 L = BrLevel.IsValidIndex(i) ? BrLevel[i] : 0;
		const FCity& C = Cities[i];
		if (L == 0)
		{
			const FString Desc = i == 0 ? FString(JRT(TEXT("Dekat kampus: ramai malam, tarif murah, sering ngutang.")))
				: i == 1 ? FString(JRT(TEXT("Di dalam mal: pelanggan royal, sewa mahal.")))
				: FString(JRT(TEXT("Kampung padat: ramai bocil, emak-emak sering datang.")));
			Out.Add({ FName(*FString::Printf(TEXT("cabang%d"), i)), JRPrintf(JRT(TEXT("Buka cabang %s")), *BranchName(i)), Desc, C.Price, FString() });
		}
		else
		{
			Out.Add({ FName(*FString::Printf(TEXT("cabangup%d"), i)), JRPrintf(JRT(TEXT("Tambah lantai cabang %s (lantai %d)")), *BranchName(i), FMath::Min(L + 1, MaxLevel)),
				JRT(TEXT("Lebih banyak unit: pelanggan cabang bertambah, sewa ikut naik.")), C.Upgrade, L >= MaxLevel ? FString(JRT(TEXT("Sudah maksimal"))) : FString() });
		}
	}
}

bool AJRGameMode::BuyBranch(FName Id)
{
	EnsureBranchArrays();
	const FString S = Id.ToString();
	const bool bUp = S.StartsWith(TEXT("cabangup"));
	const int32 i = FCString::Atoi(*S.RightChop(bUp ? 8 : 6));
	if (!BrLevel.IsValidIndex(i)) return false;
	if (bUp)
	{
		BrLevel[i] = FMath::Min(MaxLevel, BrLevel[i] + 1);
		AddToast(JRPrintf(JRT(TEXT("Cabang %s kini %d lantai!")), *BranchName(i), BrLevel[i]), Good);
		return true;
	}
	BrLevel[i] = 1; BrRep[i] = 50.f; BrDays[i] = 0; BrProblem[i] = -1; BrStolen[i] = 0.f;
	Celebrate();
	JRSound::Play2D(this, TEXT("SFX_Kaset_Emas"), 0.8f);
	AddToast(JRPrintf(JRT(TEXT("Cabang %s dibuka! Sekarang pilih manajernya.")), *BranchName(i)), Good);
	BranchHire(i);
	return true;
}

/* ---------- HP > Info ---------- */

void AJRGameMode::BranchInfoLines(TArray<FString>& Out) const
{
	if (BranchStep < 1) return;
	if (OpenBranches() == 0) { Out.Add(JRT(TEXT("Cabang: belum ada. Buka cabang di HP > Toko."))); return; }
	for (int32 i = 0; i < NumBranches; ++i)
	{
		if (!BrLevel.IsValidIndex(i) || BrLevel[i] <= 0) continue;
		Out.Add(JRPrintf(JRT(TEXT("Cabang %s (%d lantai): setoran %s, reputasi %d, manajer %s%s")), *BranchName(i), BrLevel[i], *JRFormatRp(BrLastNet[i]),
			FMath::RoundToInt(BrRep[i]), *ManagerName(BrMgrName[i]), BrProblem[i] >= 0 ? JRT(TEXT(" [ada masalah]")) : TEXT("")));
	}
}

/* ---------- Uji otomatis: -jrautotest -jrera3 -jrsagatest -jrcabangtest ---------- */

void AJRGameMode::RunBranchTest()
{
	EnsureBranchArrays();
	ArenaStep = 2; ArenaDay = Day; Money = 200000000.f; Rep = 92.f;
	int32 Pick = 0;
	auto Drain = [this, &Pick]()
	{
		for (int32 Guard = 0; Choices.Num() > 0 && Guard < 20; ++Guard)
		{
			const int32 N = FMath::Max(1, Choices[0].Labels.Num());
			UE_LOG(LogTemp, Display, TEXT("JR_CABANG   dialog \"%s\" -> pilihan %d/%d"), *Choices[0].Title, Pick % N + 1, N);
			ResolveChoice(Pick % N);
			++Pick;
		}
	};
	const int32 Start = Day;
	for (int32 D = Start + 1; D <= Start + 150; ++D)
	{
		Day = D;
		Stats = FJRDayStats();
		BranchMorning();
		Drain();
		const int32 T = D - Start;
		auto Buy = [&](const TCHAR* Id) { const bool b = BuyItem(Id); UE_LOG(LogTemp, Display, TEXT("JR_CABANG   beli %s=%d"), Id, b ? 1 : 0); Drain(); };
		if (T == 10) Buy(TEXT("cabang0"));
		if (T == 25) Buy(TEXT("cabang2"));
		if (T == 40) Buy(TEXT("cabang1"));
		if (T == 55) { Buy(TEXT("cabangup0")); Buy(TEXT("cabangup2")); }
		if (T == 70) { Buy(TEXT("cabangup1")); Buy(TEXT("cabangup0")); }
		if (T == 85) { Buy(TEXT("cabangup2")); Buy(TEXT("cabangup1")); }
		ReportLines.Reset();
		BranchEndDay();
		Drain();
		if (T % 10 == 0)
		{
			TArray<FString> Lines; BranchInfoLines(Lines);
			UE_LOG(LogTemp, Display, TEXT("JR_CABANG hari=%d buka=%d kas=%.0f curian=[%.0f %.0f %.0f] info=[%s]"), D, OpenBranches(), Money,
				BrStolen[0], BrStolen[1], BrStolen[2], *FString::Join(Lines, TEXT(" | ")));
		}
	}
	UE_LOG(LogTemp, Display, TEXT("JR_CABANG_DONE endings=%d level=[%d %d %d] rep=[%.0f %.0f %.0f]"), SeenEndings, BrLevel[0], BrLevel[1], BrLevel[2], BrRep[0], BrRep[1], BrRep[2]);
}
