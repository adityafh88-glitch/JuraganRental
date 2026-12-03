// Babak lanjutan setelah Juragan Sejati: supaya game tidak "tamat" di Era 3.
// - Gedung Game Center dijual pemiliknya (beli = bebas sewa, ending "Pemilik Gedung"; telat = sewa naik).
// - Saingan "Rental Bang Joni" di seberang jalan: mengurangi pengunjung sampai dikalahkan (ending "Raja Rental Kampung").
// - Preman minta uang keamanan (ruko ke atas) dan THR menjelang Lebaran: tekanan uang berulang.
// - Tantangan Juragan mingguan berhadiah kaset legendaris (koleksi 8 kaset, ending "Kolektor Kaset").

#include "JRGameMode.h"
#include "JRLang.h"
#include "Misc/CommandLine.h"

#include "JRStation.h"
#include "JRSound.h"

namespace JRLocal_Saga
{
	const FLinearColor Good(0.36f, 0.79f, 0.54f);
	const FLinearColor Bad(0.94f, 0.42f, 0.36f);
	const FLinearColor Info(0.37f, 0.70f, 1.f);
	constexpr float GedungPrice = 25000000.f;
	constexpr float GedungLatePrice = 35000000.f;
	constexpr int32 NumChallenges = 5;
	constexpr int32 EndPemilik = 16, EndRaja = 32, EndKolektor = 64;	// bit SeenEndings
}
using namespace JRLocal_Saga;

static bool SagaOpen(const AJRGameMode* G) { return G->Era >= 3 && (G->SeenEndings & 1) != 0; }

/* ---------- Koleksi kaset ---------- */

int32 AJRGameMode::NumKaset() { return 8; }

FString AJRGameMode::KasetName(int32 i)
{
	switch (i)
	{
	case 0: return JRT(TEXT("Bola Kampung 98"));
	case 1: return JRT(TEXT("Tinju Jalanan"));
	case 2: return JRT(TEXT("Balap Liar Turbo"));
	case 3: return JRT(TEXT("Ninja Sakti"));
	case 4: return JRT(TEXT("Gulat Raja"));
	case 5: return JRT(TEXT("Monster Saku Biru"));
	case 6: return JRT(TEXT("Pulau Harta Karun"));
	default: return JRT(TEXT("Silat Legenda"));
	}
}

/* ---------- Sewa & pengunjung ---------- */

float AJRGameMode::RentToday() const
{
	return Layout().Rent * RentMul;
}

float AJRGameMode::RivalSpawnMul() const
{
	// Kekuatan 60 = pengunjung -15%, kekuatan 100 = -25%.
	return RivalPower > 0 ? 1.f - RivalPower / 400.f : 1.f;
}

/* ---------- Pagi hari ---------- */

void AJRGameMode::SagaMorning()
{
	if (PromoId > 0 || bBalance) return;
	const bool bForce = FParse::Param(FCommandLine::Get(), TEXT("jrsaga"));
	auto Pay = [this](float Amount) { Money -= Amount; Stats.Stock += Amount; };

	// 1. Gedung dijual (sekali, hari pertama setelah Juragan Sejati)
	if (SagaOpen(this) && SagaStep == 0)
	{
		SagaStep = 1;
		SagaDeadline = Day + 30;
		PushChoice(JRT(TEXT("Gedung mau dijual")),
			JRPrintf(JRT(TEXT("Koh Liong, pemilik gedung Game Center, datang membawa map. \"Juragan, saya mau pensiun ke Bandung. Gedung ini saya jual %s. Kalau dalam 30 hari belum dibeli, maaf, sewanya terpaksa saya naikkan dua kali lipat.\"")), *JRFormatRp(GedungPrice)),
			{ JRT(TEXT("\"Saya kumpulkan uangnya, Koh!\"")) },
			{ [this]() { AddToast(JRT(TEXT("Target baru: beli gedung lewat HP > Toko.")), Info); } });
		return;
	}
	if (SagaStep == 1 && Day > SagaDeadline && RentMul < 2.f)
	{
		RentMul = 2.f;
		AddToast(JRT(TEXT("Gedung belum terbeli. Koh Liong menaikkan sewa dua kali lipat.")), Bad);
	}

	// 2. Saingan muncul 3 hari setelah tawaran gedung
	if (SagaStep >= 1 && RivalPower == 0 && Day >= SagaDeadline - 27)
	{
		RivalPower = 60;
		AddMoment(EJRMoment::Rival);
		PushChoice(JRT(TEXT("Saingan baru!")),
			JRT(TEXT("Spanduk besar terpasang di seberang jalan: \"RENTAL BANG JONI: PS lebih baru, AC lebih dingin!\" Sebagian pelanggan mulai melirik ke sana.")),
			{ JRT(TEXT("\"Kita lihat siapa juragan sebenarnya\"")) },
			{ [this]() { AddToast(JRT(TEXT("Kalahkan Bang Joni: jaga reputasi tinggi, pelanggan puas, dan gelar turnamen.")), Info); } });
		return;
	}

	// 3. Aksi mingguan Bang Joni
	if (RivalPower > 0 && (Day % 7 == 2 || bForce))
	{
		const float Promo = 150000.f, Prize = 100000.f;
		if (FMath::RandBool())
		{
			PushChoice(JRT(TEXT("Bang Joni banting harga!")),
				JRT(TEXT("Bang Joni pasang tarif setengah harga seminggu. Bocil-bocil berbondong ke seberang jalan.")),
				{ JRPrintf(JRT(TEXT("Promo balik: voucher main gratis (%s)")), *JRFormatRp(Promo)),
				  JRPrintf(JRT(TEXT("Tantang turnamen persahabatan (hadiah %s)")), *JRFormatRp(Prize)),
				  JRT(TEXT("Abaikan saja")) },
				{ [this, Pay, Promo]() { Pay(Promo); RivalPower = FMath::Max(1, RivalPower - 12); AddToast(JRT(TEXT("Voucher laris. Pelanggan balik lagi ke rentalmu.")), Good); },
				  [this, Pay, Prize]()
				  {
					  Pay(Prize);
					  const bool bWin = Rep >= 85.f || FMath::FRand() < 0.5f;
					  RivalPower = FMath::Max(1, RivalPower - (bWin ? 20 : 5));
					  if (bWin) { Stats.RepDelta += 2.f; AddToast(JRT(TEXT("Timmu menang telak! Warga bilang rentalmu tetap nomor satu. Reputasi +2")), Good); }
					  else AddToast(JRT(TEXT("Kalah tipis. Tapi turnamennya seru, penonton tetap senang.")), Info);
				  },
				  [this]() { RivalPower = FMath::Min(100, RivalPower + 10); Stats.RepDelta -= 1.f; AddToast(JRT(TEXT("Bang Joni makin percaya diri. Reputasi -1")), Bad); } });
		}
		else
		{
			const float Bonus = 50000.f;
			PushChoice(JRT(TEXT("Pelanggan tetap dirayu")),
				JRT(TEXT("Anak buah Bang Joni membagikan brosur di depan rentalmu dan merayu pelanggan tetap pindah.")),
				{ JRPrintf(JRT(TEXT("Kasih kartu member gratis (%s)")), *JRFormatRp(Bonus)), JRT(TEXT("Tegur baik-baik")), JRT(TEXT("Biarkan")) },
				{ [this, Pay, Bonus]() { Pay(Bonus); RivalPower = FMath::Max(1, RivalPower - 8); AddToast(JRT(TEXT("Pelanggan tetap bangga punya kartu member. Mereka bertahan.")), Good); },
				  [this]() { if (FMath::RandBool()) { RivalPower = FMath::Max(1, RivalPower - 5); AddToast(JRT(TEXT("Anak buah Bang Joni minta maaf dan pergi.")), Good); } else { Regulars = FMath::Max(0, Regulars - 1); AddToast(JRT(TEXT("Mereka cuek. Satu pelanggan tetap pindah ke seberang.")), Bad); } },
				  [this]() { Regulars = FMath::Max(0, Regulars - 1); RivalPower = FMath::Min(100, RivalPower + 8); AddToast(JRT(TEXT("Satu pelanggan tetap pindah ke Rental Bang Joni.")), Bad); } });
		}
		return;
	}

	// 4. THR menjelang Lebaran (tiap 30 hari, mulai di ruko)
	if (Era >= 2 && Day >= 28 && Day % 30 == 28)
	{
		const float K = Era >= 3 ? 3.f : 1.5f;
		const float StaffThr = FMath::RoundToFloat(TotalWages() * 8.f / 1000.f) * 1000.f;
		const float Ormas = 50000.f * K;
		const FString Body = StaffThr > 0.f
			? JRPrintf(JRT(TEXT("Sebentar lagi Lebaran. Karyawanmu berharap THR (%s). Dua pemuda kampung juga datang membawa amplop \"THR keamanan lingkungan\" (%s).")), *JRFormatRp(StaffThr), *JRFormatRp(Ormas))
			: JRPrintf(JRT(TEXT("Sebentar lagi Lebaran. Dua pemuda kampung datang membawa amplop \"THR keamanan lingkungan\" (%s).")), *JRFormatRp(Ormas));
		PushChoice(JRT(TEXT("Menjelang Lebaran")), Body,
			{ JRPrintf(JRT(TEXT("Bagi THR semua (%s)")), *JRFormatRp(StaffThr + Ormas)),
			  StaffThr > 0.f ? JRPrintf(JRT(TEXT("THR karyawan saja (%s)")), *JRFormatRp(StaffThr)) : FString(JRT(TEXT("Kasih sirup dan kue saja"))),
			  JRT(TEXT("Tidak ada THR tahun ini")) },
			{ [this, Pay, StaffThr, Ormas]() { Pay(StaffThr + Ormas); Stats.RepDelta += 3.f; AddMood(5); AddToast(JRT(TEXT("Semua senang. Pemuda kampung janji jaga rentalmu saat malam takbiran. Reputasi +3")), Good); },
			  [this, Pay, StaffThr]()
			  {
				  Pay(StaffThr > 0.f ? StaffThr : 20000.f);
				  if (FMath::RandBool()) { Stats.RepDelta -= 2.f; AddToast(JRT(TEXT("Pemuda kampung pulang menggerutu. Malamnya spanduk rentalmu dicoret. Reputasi -2")), Bad); }
				  else AddToast(JRT(TEXT("Pemuda kampung mengerti. \"Ya sudah, Bang, semoga makin laris.\"")), Info);
			  },
			  [this]() { Stats.RepDelta -= 4.f; AddMood(-5); AddToast(JRT(TEXT("Karyawan kecewa dan kabar pelit cepat menyebar. Reputasi -4")), Bad); } });
		return;
	}

	// 5. Tantangan Juragan mingguan (setelah Juragan Sejati)
	if (SagaOpen(this) && WeekChallenge < 0)
	{
		WeekChallenge = FMath::RandRange(0, NumChallenges - 1);
		WeekStart = Day;
		WeekProgress = 0.f;
		WeekTrips = 0;
		AddToast(JRPrintf(JRT(TEXT("Tantangan Juragan minggu ini: %s")), *SagaInfoLines()[0]), Info);
	}
}

/* ---------- Preman (kejadian kampung, ruko ke atas) ---------- */

void AJRGameMode::PremanEvent()
{
	const float K = Era >= 3 ? 3.f : 1.5f;
	const float Fee = 50000.f * K, Rt = 30000.f * K;
	auto Pay = [this](float Amount) { Money -= Amount; Stats.Stock += Amount; };
	PushChoice(JRT(TEXT("Preman minta uang keamanan")),
		JRPrintf(JRT(TEXT("Dua pria bertato bersandar di pintu. \"Usaha rame nih, Bos. Uang keamanan %s, biar nggak ada yang ganggu.\"")), *JRFormatRp(Fee)),
		{ JRPrintf(JRT(TEXT("Bayar (%s)")), *JRFormatRp(Fee)), JRT(TEXT("Lawan!")), JRPrintf(JRT(TEXT("Lapor Pak RT (uang ronda %s)")), *JRFormatRp(Rt)) },
		{ [this, Pay, Fee]() { Pay(Fee); AddToast(JRT(TEXT("Preman pergi sambil menghitung uang. Aman... untuk sekarang.")), Info); },
		  [this, Pay, Fee]()
		  {
			  if (FMath::FRand() < 0.5f + Rep / 400.f)
			  {
				  Stats.RepDelta += 3.f;
				  PremanFreeUntil = Day + 10;
				  AddToast(JRT(TEXT("Pelanggan ikut berdiri di belakangmu. Preman kabur! Warga tepuk tangan. Reputasi +3")), Good);
			  }
			  else
			  {
				  Pay(Fee * 2.f);
				  Stats.RepDelta -= 1.f;
				  for (AJRStation* S : Stations) if (S && !S->bBroken && !S->Customer) { S->bBroken = true; break; }
				  AddToast(JRT(TEXT("Ricuh! Satu unit rusak dan kamu harus berobat. Reputasi -1")), Bad);
			  }
		  },
		  [this, Pay, Rt]() { Pay(Rt); PremanFreeUntil = Day + 14; Stats.RepDelta += 1.f; AddToast(JRT(TEXT("Pak RT dan hansip berjaga. Preman tidak berani datang dua minggu. Reputasi +1")), Good); } });
}

/* ---------- Turnamen & tutup toko ---------- */

void AJRGameMode::SagaOnTournament()
{
	if (RivalPower > 0) RivalPower = FMath::Max(1, RivalPower - 10);
	if (WeekChallenge == 3) WeekProgress = 1.f;
}

void AJRGameMode::SagaEndDay()
{
	if (PromoId > 0) return;
	// Saingan melemah bila rentalmu dicintai warga.
	if (RivalPower > 0)
	{
		// Tiap hari Bang Joni juga berusaha (+1). Reputasi 100 + kepuasan 85: -3/hari, jadi ia bertahan
		// ±3 minggu kecuali dilawan dengan turnamen/promo.
		int32 D = FMath::Max(0, FMath::RoundToInt((Rep - 85.f) / 5.f)) + (LastAvgSat >= 85.f ? 1 : 0) - 1;
		RivalPower = FMath::Clamp(RivalPower - D, 0, 100);
		if (RivalPower <= 0)
		{
			RivalPower = -1;
			ReportLines.Add(JRT(TEXT("Rental Bang Joni tutup! Spanduknya diturunkan, pelanggannya kembali ke rentalmu.")));
			if (!(SeenEndings & EndRaja))
			{
				SeenEndings |= EndRaja;
				UnlockEnding(TEXT("rajakampung"), JRT(TEXT("Bang Joni datang menyalami. \"Saya kalah, Juragan. Warga kampung ini cuma mau main di tempatmu.\" Rolling door di seberang jalan tertutup untuk terakhir kalinya.")));
			}
		}
		else ReportLines.Add(JRPrintf(JRT(TEXT("Saingan Rental Bang Joni: kekuatan %d/100 (pengunjung -%d%%).")), RivalPower, FMath::RoundToInt((1.f - RivalSpawnMul()) * 100.f)));
	}

	// Tantangan mingguan
	if (WeekChallenge >= 0)
	{
		WeekTrips += Stats.Trips;
		switch (WeekChallenge)
		{
		case 1: WeekProgress += LastNet; break;
		case 2: WeekProgress += Stats.Paid; break;
		case 4: if (LastAvgSat >= 75.f) WeekProgress += 1.f; break;
		default: break;
		}
		const bool bDone = (WeekChallenge == 1 && WeekProgress >= 3000000.f) || (WeekChallenge == 2 && WeekProgress >= 150.f)
			|| (WeekChallenge == 3 && WeekProgress >= 1.f) || (WeekChallenge == 4 && WeekProgress >= 5.f)
			|| (WeekChallenge == 0 && Day >= WeekStart + 6 && WeekTrips == 0);
		const bool bOver = Day >= WeekStart + 6;
		if (bDone)
		{
			const float Reward = 500000.f;
			Money += Reward;
			Stats.Bonus += Reward;
			AddXp(30);
			TArray<int32> Missing;
			for (int32 i = 0; i < NumKaset(); ++i) if (!(KasetMask & (1 << i))) Missing.Add(i);
			if (Missing.Num() > 0)
			{
				const int32 K = Missing[FMath::RandRange(0, Missing.Num() - 1)];
				KasetMask |= 1 << K;
				ReportLines.Add(JRPrintf(JRT(TEXT("Tantangan Juragan selesai! Hadiah %s + kaset legendaris \"%s\".")), *JRFormatRp(Reward), *KasetName(K)));
				JRSound::Play2D(this, TEXT("SFX_Kaset_Emas"), 0.8f);
			}
			else ReportLines.Add(JRPrintf(JRT(TEXT("Tantangan Juragan selesai! Hadiah %s.")), *JRFormatRp(Reward)));
			Celebrate();
			if (Missing.Num() <= 1 && !(SeenEndings & EndKolektor))
			{
				SeenEndings |= EndKolektor;
				UnlockEnding(TEXT("kolektor"), JRT(TEXT("Lemari kaca di Game Center kini penuh delapan kaset legendaris. Kolektor dari kota jauh datang hanya untuk memotretnya.")));
			}
			WeekChallenge = -1;
		}
		else if (bOver)
		{
			ReportLines.Add(JRT(TEXT("Tantangan Juragan minggu ini gagal. Tantangan baru besok.")));
			WeekChallenge = -1;
		}
	}
}

/* ---------- Toko: beli gedung ---------- */

void AJRGameMode::AddSagaItems(TArray<FJRShopItem>& Out) const
{
	if (SagaStep != 1) return;
	const float Price = RentMul >= 2.f ? GedungLatePrice : GedungPrice;
	Out.Add({ TEXT("gedung"), JRT(TEXT("Beli gedung Game Center")),
		JRT(TEXT("Gedung jadi milikmu: bebas sewa selamanya. Koh Liong pensiun dengan tenang.")), (int32)Price, FString() });
}

bool AJRGameMode::BuySaga(FName Id)
{
	if (Id != TEXT("gedung")) return false;
	SagaStep = 2;
	RentMul = 0.f;
	Celebrate();
	JRSound::Play2D(this, TEXT("SFX_Kaset_Emas"), 0.8f);
	if (!(SeenEndings & EndPemilik))
	{
		SeenEndings |= EndPemilik;
		UnlockEnding(TEXT("pemilik"), JRT(TEXT("Koh Liong menyerahkan sertifikat gedung sambil tersenyum. \"Dulu saya kira anak garasi ini cuma main-main.\" Game Center itu kini benar-benar milikmu, tanpa sewa, tanpa tagihan bulanan.")));
	}
	return true;
}

/* ---------- HP > Info ---------- */

TArray<FString> AJRGameMode::SagaInfoLines() const
{
	TArray<FString> Out;
	if (WeekChallenge >= 0)
	{
		switch (WeekChallenge)
		{
		case 0: Out.Add(JRPrintf(JRT(TEXT("Seminggu tanpa MCB turun (MCB turun %d kali)")), WeekTrips + Stats.Trips)); break;
		case 1: Out.Add(JRPrintf(JRT(TEXT("Untung bersih Rp 3 juta seminggu (%s)")), *JRFormatRp(WeekProgress))); break;
		case 2: Out.Add(JRPrintf(JRT(TEXT("150 pelanggan bayar seminggu (%d)")), FMath::RoundToInt(WeekProgress) + Stats.Paid)); break;
		case 3: Out.Add(WeekProgress >= 1.f ? FString(JRT(TEXT("Gelar turnamen sampai final (selesai)"))) : FString(JRT(TEXT("Gelar turnamen sampai final")))); break;
		default: Out.Add(JRPrintf(JRT(TEXT("Kepuasan 75+ selama 5 hari (%d/5)")), FMath::RoundToInt(WeekProgress))); break;
		}
		Out[0] = JRPrintf(JRT(TEXT("Tantangan: %s, sisa %d hari")), *Out[0], FMath::Max(0, WeekStart + 6 - Day));
	}
	if (SagaStep == 1) Out.Add(JRPrintf(JRT(TEXT("Gedung dijual Koh Liong: %s")), *JRFormatRp(RentMul >= 2.f ? GedungLatePrice : GedungPrice)));
	else if (SagaStep == 2) Out.Add(JRT(TEXT("Gedung milik sendiri: bebas sewa")));
	if (RivalPower > 0) Out.Add(JRPrintf(JRT(TEXT("Saingan Bang Joni: kekuatan %d/100")), RivalPower));
	else if (RivalPower < 0) Out.Add(JRT(TEXT("Rental Bang Joni sudah tutup")));
	if (SagaOpen(this) || KasetMask) Out.Add(JRPrintf(JRT(TEXT("Koleksi kaset legendaris: %d/%d")), FMath::CountBits(KasetMask), NumKaset()));
	ArenaInfoLines(Out);	// Arena Esports (JRArena.cpp)
	BranchInfoLines(Out);	// cabang (JRBranch.cpp)
	return Out;
}

/* ---------- Uji otomatis: -jrautotest -jrera3 -jrsagatest ---------- */
// Mensimulasikan 50 hari setelah Juragan Sejati tanpa menunggu waktu nyata: semua dialog dijawab bergiliran,
// statistik harian dipalsukan, lalu status babak lanjutan dicatat ke log (JR_SAGA ...).

void AJRGameMode::RunSagaTest()
{
	SeenEndings |= 1;
	Era = 3;
	Rep = 90.f;
	Money = 2000000.f;
	int32 Pick = 0;
	auto Drain = [this, &Pick]()
	{
		for (int32 Guard = 0; Choices.Num() > 0 && Guard < 20; ++Guard)
		{
			const int32 N = FMath::Max(1, Choices[0].Labels.Num());
			UE_LOG(LogTemp, Display, TEXT("JR_SAGA   dialog \"%s\" -> pilihan %d/%d"), *Choices[0].Title, Pick % N + 1, N);
			ResolveChoice(Pick % N);
			++Pick;
		}
	};
	for (int32 D = 10; D <= 60; ++D)
	{
		Day = D;
		Stats = FJRDayStats();
		SagaMorning();
		Drain();
		if (D == 12) { PremanEvent(); Drain(); PremanEvent(); Drain(); PremanEvent(); Drain(); }
		if (D == 20)
		{
			Money = 40000000.f;
			const bool bOk = BuyItem(TEXT("gedung"));
			UE_LOG(LogTemp, Display, TEXT("JR_SAGA   beli gedung=%d"), bOk ? 1 : 0);
			Drain();
		}
		if (D == 30) { SagaOnTournament(); }
		Stats.Paid = 30; Stats.Trips = 0;
		LastNet = 600000.f; LastAvgSat = 82.f;
		ReportLines.Reset();
		SagaEndDay();
		Drain();
		for (const FString& L : ReportLines) UE_LOG(LogTemp, Display, TEXT("JR_SAGA   laporan: %s"), *L);
		UE_LOG(LogTemp, Display, TEXT("JR_SAGA hari=%d step=%d sewa=%.0f rival=%d spawn=%.2f tantangan=%d progres=%.0f kaset=%d kas=%.0f info=[%s]"),
			Day, SagaStep, RentToday(), RivalPower, RivalSpawnMul(), WeekChallenge, WeekProgress, KasetMask, Money, *FString::Join(SagaInfoLines(), TEXT(" | ")));
	}
	UE_LOG(LogTemp, Display, TEXT("JR_SAGA_DONE endings=%d"), SeenEndings);
}
