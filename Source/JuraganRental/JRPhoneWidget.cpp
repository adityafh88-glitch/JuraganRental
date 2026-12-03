#include "JRPhoneWidget.h"
#include "JRLang.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/ScrollBox.h"
#include "Components/SizeBox.h"
#include "Components/Spacer.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Styling/CoreStyle.h"
#include "JRGameMode.h"
#include "JRStation.h"
#include "JRSound.h"
#include "JRHUD.h"
#include "JRSettings.h"
#include "JRStyle.h"
#include "Components/ButtonSlot.h"
#include "GameFramework/PlayerController.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/CommandLine.h"

namespace JRLocal_PhoneWidget
{
	// Palet HP jadul: bodi abu tua, layar LCD hijau.
	const FLinearColor BodyColor = FLinearColor(0.035f, 0.04f, 0.05f, 0.97f);
	const FLinearColor Lcd = FLinearColor(0.42f, 0.55f, 0.24f);
	const FLinearColor LcdInk = FLinearColor(0.03f, 0.06f, 0.02f);
	const FLinearColor LcdMuted = FLinearColor(0.10f, 0.17f, 0.06f);
	const FLinearColor BtnColor = FLinearColor(0.10f, 0.16f, 0.06f);
	const FLinearColor BtnSelected = FLinearColor(0.02f, 0.04f, 0.01f);
	const FLinearColor Led = FLinearColor(1.f, 0.76f, 0.29f);

	FSlateBrush Rounded(float Radius)
	{
		FSlateBrush B;
		B.DrawAs = ESlateBrushDrawType::RoundedBox;
		B.OutlineSettings.RoundingType = ESlateBrushRoundingType::FixedRadius;
		B.OutlineSettings.CornerRadii = FVector4(Radius, Radius, Radius, Radius);
		return B;
	}
}
using namespace JRLocal_PhoneWidget;

/* ---------- Tombol ---------- */

void UJRPhoneButton::Bind(TFunction<void()> InAction)
{
	Action = MoveTemp(InAction);
	OnClicked.AddUniqueDynamic(this, &UJRPhoneButton::HandleClicked);
}

void UJRPhoneButton::HandleClicked()
{
	JRSound::Play2D(this, TEXT("SFX_HP_Tombol"), 0.6f);
	if (Action) Action();
}

/* ---------- Susunan widget ---------- */

TSharedRef<SWidget> UJRPhoneWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		BuildTree();
	}
	return Super::RebuildWidget();
}

UTextBlock* UJRPhoneWidget::MakeText(const FString& Text, int32 Size, const FLinearColor& Color, bool bBold)
{
	UTextBlock* T = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	T->SetText(FText::FromString(Text));
	T->SetFont(FCoreStyle::GetDefaultFontStyle(bBold ? "Bold" : "Regular", Size));
	T->SetColorAndOpacity(FSlateColor(Color));
	T->SetAutoWrapText(true);
	return T;
}

UJRPhoneButton* UJRPhoneWidget::MakeButton(const FString& Label, TFunction<void()> Action, bool bEnabled, bool bSelected)
{
	UJRPhoneButton* B = WidgetTree->ConstructWidget<UJRPhoneButton>(UJRPhoneButton::StaticClass());
	// Tombol nonaktif digambar sebagai kotak garis terang dengan teks gelap supaya tetap terbaca di layar LCD.
	B->SetIsEnabled(bEnabled);
	UTextBlock* T = MakeText(Label, 13, LcdInk, true);
	T->SetAutoWrapText(false);
	T->SetJustification(ETextJustify::Center);
	if (UButtonSlot* BS = Cast<UButtonSlot>(B->SetContent(T))) BS->SetPadding(FMargin(10.f, 7.f));
	JRStyle::Apply(B, bSelected ? JRStyle::EBtn::TabActive : bEnabled ? JRStyle::EBtn::Primary : JRStyle::EBtn::Disabled, 12.f, JRStyle::ETheme::Lcd);
	B->Bind(MoveTemp(Action));
	return B;
}

void UJRPhoneWidget::AddLine(UWidget* Widget, float Top)
{
	UVerticalBoxSlot* S = Content->AddChildToVerticalBox(Widget);
	S->SetPadding(FMargin(0.f, Top, 0.f, 0.f));
}

void UJRPhoneWidget::BuildTree()
{
	UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), TEXT("Root"));
	WidgetTree->RootWidget = Root;

	USizeBox* Size = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
	Size->SetWidthOverride(400.f);
	Size->SetHeightOverride(660.f);
	UOverlaySlot* RootSlot = Root->AddChildToOverlay(Size);
	RootSlot->SetHorizontalAlignment(HAlign_Right);
	RootSlot->SetVerticalAlignment(VAlign_Center);
	RootSlot->SetPadding(FMargin(0.f, 40.f, 48.f, 0.f));

	// Bodi HP
	UBorder* Body = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
	Body->SetBrush(Rounded(36.f));
	Body->SetBrushColor(BodyColor);
	Body->SetPadding(FMargin(22.f, 20.f));
	Size->AddChild(Body);

	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Body->SetContent(Col);

	// Kepala HP: merek + kas
	UHorizontalBox* Head = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
	UTextBlock* Brand = MakeText(TEXT("JR-3310"), 14, FLinearColor(0.75f, 0.77f, 0.8f), true);
	Brand->SetAutoWrapText(false);
	Head->AddChildToHorizontalBox(Brand)->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	HeaderMoney = MakeText(TEXT(""), 14, Led, true);
	HeaderMoney->SetAutoWrapText(false);
	Head->AddChildToHorizontalBox(HeaderMoney)->SetVerticalAlignment(VAlign_Center);
	// Tombol tutup (wajib untuk layar sentuh: tombol HP di layar tertutup oleh HP ini)
	USizeBox* CloseBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
	CloseBox->SetWidthOverride(64.f);
	CloseBox->SetHeightOverride(40.f);
	UJRPhoneButton* Close = MakeButton(TEXT("X"), [this]() { ClosePhone(); });
	JRStyle::Apply(Close, JRStyle::EBtn::Danger, 12.f);
	CloseBox->AddChild(Close);
	UHorizontalBoxSlot* CloseSlot = Head->AddChildToHorizontalBox(CloseBox);
	CloseSlot->SetPadding(FMargin(12.f, 0.f, 0.f, 0.f));
	CloseSlot->SetVerticalAlignment(VAlign_Center);
	Col->AddChildToVerticalBox(Head)->SetPadding(FMargin(4.f, 0.f, 4.f, 10.f));

	// Layar LCD
	UBorder* Screen = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
	Screen->SetBrush(Rounded(10.f));
	Screen->SetBrushColor(Lcd);
	Screen->SetPadding(FMargin(14.f));
	UVerticalBoxSlot* ScreenSlot = Col->AddChildToVerticalBox(Screen);
	ScreenSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

	UVerticalBox* ScreenCol = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Screen->SetContent(ScreenCol);
	TabRow = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	ScreenCol->AddChildToVerticalBox(TabRow)->SetPadding(FMargin(0.f, 0.f, 0.f, 8.f));
	UScrollBox* Scroll = WidgetTree->ConstructWidget<UScrollBox>(UScrollBox::StaticClass());
	ScreenCol->AddChildToVerticalBox(Scroll)->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	Content = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Scroll->AddChild(Content);

	// Kaki HP: petunjuk
	UTextBlock* Foot = MakeText((PLATFORM_ANDROID || PLATFORM_IOS) ? JRT(TEXT("Ketuk X untuk tutup HP")) : JRT(TEXT("Tab atau X: tutup HP")), 12, FLinearColor(0.55f, 0.58f, 0.62f));
	Foot->SetJustification(ETextJustify::Center);
	Col->AddChildToVerticalBox(Foot)->SetPadding(FMargin(0.f, 12.f, 0.f, 0.f));
}

/* ---------- Isi layar ---------- */

void UJRPhoneWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	RefreshTimer -= InDeltaTime;
	if (RefreshTimer <= 0.f)
	{
		RefreshTimer = 0.25f;
		Refresh(false);
	}
}

void UJRPhoneWidget::BuildTabs()
{
	TabRow->ClearChildren();
	UHorizontalBox* Tabs = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
	const TCHAR* Names[] = { JRT(TEXT("Toko")), JRT(TEXT("Unit")), JRT(TEXT("Kelola")), JRT(TEXT("Viralin")), JRT(TEXT("Info")), JRT(TEXT("Atur")), JRT(TEXT("Tim")) };
	// Tab "Tim" (indeks 6) hanya setelah Arena Esports dibangun
	const AJRGameMode* TG = GetWorld() ? GetWorld()->GetAuthGameMode<AJRGameMode>() : nullptr;
	const int32 NumTabs = (TG && TG->ArenaStep >= 2) ? 7 : 6;
	for (int32 i = 0; i < NumTabs; ++i)
	{
		UJRPhoneButton* B = MakeButton(Names[i], [this, i]() { CurrentTab = i; Refresh(true); }, true, CurrentTab == i);
		// Lima tab: huruf sedikit lebih kecil agar muat di layar HP (juga di layar ponsel sungguhan).
		JRStyle::Apply(B, CurrentTab == i ? JRStyle::EBtn::TabActive : JRStyle::EBtn::Tab, 14.f, JRStyle::ETheme::Lcd);
		if (UButtonSlot* BS = Cast<UButtonSlot>(B->GetContent() ? B->GetContent()->Slot : nullptr)) BS->SetPadding(FMargin(2.f, 5.f));
		if (UTextBlock* T = Cast<UTextBlock>(B->GetContent())) T->SetFont(FCoreStyle::GetDefaultFontStyle("Bold", 11));
		UHorizontalBoxSlot* S = Tabs->AddChildToHorizontalBox(B);
		S->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		S->SetPadding(FMargin(i == 0 ? 0.f : 4.f, 0.f, 0.f, 0.f));
	}
	TabRow->AddChildToVerticalBox(Tabs);
}

void UJRPhoneWidget::Refresh(bool bForce)
{
	AJRGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AJRGameMode>() : nullptr;
	if (!GM || !Content) return;

	HeaderMoney->SetText(FText::FromString(JRFormatRp(GM->Money)));

	// Tab Hari ini: cukup perbarui teksnya (angka berubah terus, jangan bangun ulang tombol).
	if (!bForce && CurrentTab == 4 && BuiltTab == 4)
	{
		FillHariIni(GM);
		return;
	}

	// Tab lain dibangun ulang hanya jika status tombolnya berubah (bukan setiap kali kas bertambah).
	FString Sig = FString::Printf(TEXT("%d|%d|%d|%d|%d|%d|%d|%d%d%d"), CurrentTab, GM->PricePS + GM->PriceVIP * 7, GM->PricePC, GM->CapVA, GM->Era, GM->bPaketMalam ? 1 : 0, GM->Phase == EJRGamePhase::Playing ? 1 : 0,
		GM->HasStaff(EJRStaff::Kasir) ? 1 : 0, GM->HasStaff(EJRStaff::Teknisi) ? 1 : 0, GM->HasStaff(EJRStaff::Koki) ? 1 : 0);
	Sig += FString::Printf(TEXT("|n%d%d|p%d"), GM->NetPlan, GM->PendingNetPlan, GM->Posts.Num());
	Sig += GM->RentalName;
	if (CurrentTab == 6)
	{
		// Tab Tim: status pemain
		Sig += FString::Printf(TEXT("|t%d|%d|%d|%d|%d|%s"), GM->TeamName.Num(), GM->TrainDay == GM->Day ? 1 : 0, GM->LeagueTier, GM->LeagueWins, GM->RivalTeam, *GM->LastScore);
		for (int32 i = 0; i < GM->TeamName.Num(); ++i) Sig += FString::Printf(TEXT("%d,%d,%d;"), FMath::RoundToInt(GM->TeamSkill[i]), GM->TeamMorale.IsValidIndex(i) ? FMath::RoundToInt(GM->TeamMorale[i]) : 0, GM->TeamFatigue.IsValidIndex(i) ? FMath::RoundToInt(GM->TeamFatigue[i]) : 0);
	}
	if (CurrentTab == 1)
	{
		// Tab Unit: XP dan status tiap tombol upgrade
		Sig += FString::Printf(TEXT("|x%d"), GM->Xp);
		for (const AJRStation* S : GM->GetStations()) Sig += FString::Printf(TEXT("%d"), S->UpLevel) + GM->UnitUpgradeLock(S);
	}
	for (const FJRShopItem& It : GM->GetShopItems())
	{
		Sig += It.Lock + (GM->Money >= It.Cost ? TEXT("1") : TEXT("0"));
	}
	if (!bForce && Sig == LastSignature) return;
	LastSignature = Sig;

	if (bForce || BuiltTab != CurrentTab) BuildTabs();
	BuiltTab = CurrentTab;
	Content->ClearChildren();
	InfoLines.Reset();
	switch (CurrentTab)
	{
	case 0: FillToko(GM); break;
	case 1: FillUnit(GM); break;
	case 2: FillTarif(GM); break;
	case 3: FillViralin(GM); break;
	case 5: FillAtur(); break;
	case 6: FillTim(GM); break;
	default: FillHariIni(GM); break;
	}
}

void UJRPhoneWidget::FillToko(AJRGameMode* GM)
{
	AddLine(MakeText(JRT(TEXT("TOKO GROSIR")), 15, LcdInk, true), 0.f);
	AddLine(MakeText(JRT(TEXT("Barang diantar kurir besok pagi. Angkat kardusnya di depan pintu.")), 11, LcdMuted), 2.f);
	for (const FJRShopItem& It : GM->GetShopItems())
	{
		AddLine(MakeText(It.Name, 14, LcdInk, true), 14.f);
		AddLine(MakeText(It.Desc, 11, LcdMuted), 2.f);
		const bool bCanPay = GM->Money >= It.Cost;
		FString Label;
		if (!It.Lock.IsEmpty()) Label = It.Lock;
		else if (!bCanPay) Label = JRPrintf(JRT(TEXT("Kas kurang (%s)")), *JRFormatRp(It.Cost));
		else Label = JRPrintf(JRT(TEXT("Beli %s")), *JRFormatRp(It.Cost));
		const FName Id = It.Id;
		const int32 Need = AJRGameMode::ItemMinLevel(Id);
		if (!It.Lock.IsEmpty() && GM->JuraganLevel() < Need)
		{
			if (LevelTipId.IsNone() && FParse::Param(FCommandLine::Get(), TEXT("jrlvtip"))) LevelTipId = Id;	// uji: buka penjelasan barang terkunci pertama
			// Terkunci level: tetap bergaya nonaktif, tetapi bisa diketuk untuk melihat cara membukanya.
			UJRPhoneButton* B = MakeButton(Label, [this, Id]() { LevelTipId = (LevelTipId == Id) ? NAME_None : Id; Refresh(true); });
			JRStyle::Apply(B, JRStyle::EBtn::Disabled, 12.f, JRStyle::ETheme::Lcd);
			AddLine(B, 6.f);
			if (LevelTipId == Id)
			{
				UE_LOG(LogTemp, Display, TEXT("JR_LVTIP shop item=%s need=%d"), *Id.ToString(), Need);
				AddLine(MakeText(JRPrintf(JRT(TEXT("Butuh Level Juragan %d (sekarang Level %d, XP %d/%d). Layani pelanggan sampai bayar, jual mi dan jasa, serta selesaikan misi untuk menambah XP.")),
					Need, GM->JuraganLevel(), GM->Xp, AJRGameMode::XpForLevel(Need)), 11, LcdInk), 4.f);
			}
			continue;
		}
		AddLine(MakeButton(Label, [this, Id]()
		{
			if (AJRGameMode* G = GetWorld()->GetAuthGameMode<AJRGameMode>()) G->BuyItem(Id);
			Refresh(true);
		}, It.Lock.IsEmpty() && bCanPay), 6.f);
	}
}

void UJRPhoneWidget::FillUnit(AJRGameMode* GM)
{
	const int32 Lv = GM->JuraganLevel();
	AddLine(MakeText(JRPrintf(JRT(TEXT("LEVEL JURAGAN %d")), Lv), 15, LcdInk, true), 0.f);
	AddLine(MakeText(Lv >= AJRGameMode::MaxJuraganLevel ? FString(JRT(TEXT("Level maksimal. Kamu juragan sejati!")))
		: JRPrintf(JRT(TEXT("XP %d / %d")), GM->Xp, AJRGameMode::XpForLevel(Lv + 1)), 13, LcdInk), 2.f);
	AddLine(MakeText(JRT(TEXT("XP dari pelanggan yang bayar, misi, turnamen, dan bisnis sampingan. Naik level membuka barang baru di Toko dan upgrade unit.")), 11, LcdMuted), 2.f);

	AddLine(MakeText(JRT(TEXT("UPGRADE UNIT")), 15, LcdInk, true), 18.f);
	AddLine(MakeText(JRPrintf(JRT(TEXT("Tiap level: tarif +Rp 500/jam (VIP +Rp 2.000), pelanggan lebih puas dan lebih jarang rusak. Perawatan %s per level per hari.")),
		*JRFormatRp(AJRGameMode::MaintPerLevel)), 11, LcdMuted), 2.f);
	TArray<AJRStation*> List;
	for (AJRStation* S : GM->GetStations()) if (S) List.Add(S);
	List.Sort([](const AJRStation& A, const AJRStation& B) { return A.Type != B.Type ? (uint8)A.Type < (uint8)B.Type : A.Index < B.Index; });
	for (AJRStation* S : List)
	{
		AddLine(MakeText(JRPrintf(JRT(TEXT("%s  Lv %d: %s")), *S->DisplayName, S->UpLevel, *AJRGameMode::UnitLevelName(S->Type, S->UpLevel)), 13, LcdInk, true), 12.f);
		const FString Lock = GM->UnitUpgradeLock(S);
		const int32 Next = S->UpLevel + 1;
		if (S->UpLevel < AJRGameMode::MaxUnitLevel)
		{
			AddLine(MakeText(JRPrintf(JRT(TEXT("Berikutnya: %s")), *AJRGameMode::UnitLevelName(S->Type, Next)), 11, LcdMuted), 2.f);
		}
		const FString Label = Lock.IsEmpty() ? JRPrintf(JRT(TEXT("Upgrade ke Lv %d: %s")), Next, *JRFormatRp(AJRGameMode::UnitUpgradeCost(S->Type, Next))) : Lock;
		TWeakObjectPtr<AJRStation> WS(S);
		AddLine(MakeButton(Label, [this, WS]()
		{
			AJRGameMode* G = GetWorld()->GetAuthGameMode<AJRGameMode>();
			if (G && WS.IsValid()) G->UpgradeUnit(WS.Get());
			Refresh(true);
		}, Lock.IsEmpty()), 6.f);
	}
}

void UJRPhoneWidget::FillViralin(AJRGameMode* GM)
{
	AddLine(MakeText(JRT(TEXT("VIRALIN")), 15, LcdInk, true), 0.f);
	AddLine(MakeText(JRPrintf(JRT(TEXT("Apa kata warganet tentang %s")), *GM->RentalName), 11, LcdMuted), 2.f);
	if (GM->Posts.Num() == 0)
	{
		AddLine(MakeText(JRT(TEXT("Belum ada yang ngomongin rentalmu. Tunggu sampai toko tutup hari ini.")), 12, LcdInk), 14.f);
		return;
	}
	for (const FJRPost& P : GM->Posts)
	{
		UBorder* Box = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
		Box->SetBrush(Rounded(10.f));
		Box->SetBrushColor(FLinearColor(0.55f, 0.68f, 0.36f));
		Box->SetPadding(FMargin(10.f, 8.f));
		UVerticalBox* V = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
		V->AddChildToVerticalBox(MakeText(P.Author, 12, LcdInk, true));
		V->AddChildToVerticalBox(MakeText(P.Text, 12, LcdInk))->SetPadding(FMargin(0.f, 2.f, 0.f, 4.f));
		V->AddChildToVerticalBox(MakeText(JRPrintf(JRT(TEXT("%d suka  -  hari ke-%d")), P.Likes, P.Day), 10, LcdMuted));
		Box->SetContent(V);
		AddLine(Box, 10.f);
	}
}

void UJRPhoneWidget::FillTarif(AJRGameMode* GM)
{
	AddLine(MakeText(JRT(TEXT("TARIF PER JAM")), 15, LcdInk, true), 0.f);
	AddLine(MakeText(JRT(TEXT("Lebih murah: lebih ramai dan pelanggan lebih puas. Lebih mahal: untung per jam naik.")), 11, LcdMuted), 2.f);
	TArray<EJRUnitType> Types = { EJRUnitType::PS, EJRUnitType::PC };
	if (GM->Era >= 3) Types.Add(EJRUnitType::VIP);
	for (EJRUnitType Type : Types)
	{
		const FString Name = Type == EJRUnitType::PS ? JRT(TEXT("Rental PS")) : Type == EJRUnitType::VIP ? JRT(TEXT("Booth VIP")) : JRT(TEXT("Warnet"));
		AddLine(MakeText(JRPrintf(JRT(TEXT("%s: %s/jam")), *Name, *JRFormatRp(GM->PriceFor(Type))), 14, LcdInk, true), 16.f);
		AddLine(MakeText(JRPrintf(JRT(TEXT("Harga wajar %s")), *JRFormatRp(GM->FairFor(Type))), 11, LcdMuted), 2.f);
		UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		for (int32 Delta : { -500, 500 })
		{
			UJRPhoneButton* B = MakeButton(Delta < 0 ? JRT(TEXT("- Rp 500")) : JRT(TEXT("+ Rp 500")), [this, Type, Delta]()
			{
				if (AJRGameMode* G = GetWorld()->GetAuthGameMode<AJRGameMode>()) G->AdjustPrice(Type, Delta);
				Refresh(true);
			});
			UHorizontalBoxSlot* S = Row->AddChildToHorizontalBox(B);
			S->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
			S->SetPadding(FMargin(Delta < 0 ? 0.f : 6.f, 0.f, 0.f, 0.f));
		}
		AddLine(Row, 6.f);
	}
	if (GM->Era >= 2)
	{
		AddLine(MakeText(JRT(TEXT("Paket malam warnet")), 14, LcdInk, true), 18.f);
		AddLine(MakeText(JRT(TEXT("Setelah 21.00 gamer bayar Rp 10.000 flat dan main sampai tutup.")), 11, LcdMuted), 2.f);
		AddLine(MakeButton(GM->bPaketMalam ? JRT(TEXT("Matikan paket malam")) : JRT(TEXT("Aktifkan paket malam")), [this]()
		{
			if (AJRGameMode* G = GetWorld()->GetAuthGameMode<AJRGameMode>()) G->TogglePaketMalam();
			Refresh(true);
		}), 6.f);
	}
	FillInternet(GM);
	FillStaff(GM);
}

void UJRPhoneWidget::FillInternet(AJRGameMode* GM)
{
	if (GM->Era < 2) return;
	AddLine(MakeText(JRT(TEXT("PROVIDER INTERNET")), 15, LcdInk, true), 22.f);
	AddLine(MakeText(JRT(TEXT("Ganti provider berlaku mulai besok pagi.")), 11, LcdMuted), 2.f);
	for (int32 Plan = 0; Plan < 3; ++Plan)
	{
		const bool bNow = GM->NetPlan == Plan;
		const bool bNext = GM->PendingNetPlan == Plan;
		AddLine(MakeText(JRPrintf(JRT(TEXT("%s  (%s/hari)%s")), AJRGameMode::NetName(Plan), *JRFormatRp(AJRGameMode::NetCost(Plan)),
			bNow ? JRT(TEXT("  - DIPAKAI")) : bNext ? JRT(TEXT("  - MULAI BESOK")) : TEXT("")), 14, LcdInk, true), 12.f);
		AddLine(MakeText(AJRGameMode::NetDesc(Plan), 11, LcdMuted), 2.f);
		if (!bNow && !bNext)
		{
			AddLine(MakeButton(JRT(TEXT("Pilih")), [this, Plan]()
			{
				if (AJRGameMode* G = GetWorld()->GetAuthGameMode<AJRGameMode>()) G->ChooseNetPlan(Plan);
				Refresh(true);
			}), 6.f);
		}
	}
}

void UJRPhoneWidget::ClosePhone()
{
	if (APlayerController* PC = GetOwningPlayer())
	{
		if (AJRHUD* Hud = Cast<AJRHUD>(PC->GetHUD())) Hud->SetPhoneOpen(false);
	}
}

void UJRPhoneWidget::FillAtur()
{
	UJRSettingsSave* S = JRSettings::Get();
	AddLine(MakeText(TEXT("PENGATURAN"), 15, LcdInk, true), 0.f);

	auto Toggle = [this](const FString& Title, const FString& Desc, const FString& Label, TFunction<void()> Change)
	{
		AddLine(MakeText(Title, 14, LcdInk, true), 16.f);
		AddLine(MakeText(Desc, 11, LcdMuted), 2.f);
		AddLine(MakeButton(Label, [this, Change]()
		{
			Change();
			JRSettings::Save();
			Refresh(true);
		}), 6.f);
	};

	Toggle(JRT(TEXT("Efek suara")), JRT(TEXT("Bunyi unit, kasir, kompor, motor lewat.")),
		S->bSfx ? JRT(TEXT("NYALA (ketuk untuk matikan)")) : JRT(TEXT("MATI (ketuk untuk nyalakan)")),
		[S]() { S->bSfx = !S->bSfx; JRSound::ApplySettings(); });
	Toggle(JRT(TEXT("Suara karakter")), JRT(TEXT("Celetukan pelanggan, Emak, dan Pak RT.")),
		S->bVoice ? JRT(TEXT("NYALA (ketuk untuk matikan)")) : JRT(TEXT("MATI (ketuk untuk nyalakan)")),
		[S]() { S->bVoice = !S->bVoice; });
	Toggle(JRT(TEXT("Musik radio")), JRT(TEXT("Lagu dari radio di meja kasir. Tekan radionya untuk ganti lagu.")),
		S->bMusic ? JRT(TEXT("NYALA (ketuk untuk matikan)")) : JRT(TEXT("MATI (ketuk untuk nyalakan)")),
		[S]() { S->bMusic = !S->bMusic; });
	Toggle(JRT(TEXT("Joystick layar")), JRT(TEXT("Tetap: joystick diam di pojok dan selalu terlihat. Ikut jari: muncul di tempat jari menyentuh.")),
		S->bJoystickFixed ? JRT(TEXT("TETAP (ketuk untuk ikut jari)")) : JRT(TEXT("IKUT JARI (ketuk untuk tetap)")),
		[this, S]()
		{
			S->bJoystickFixed = !S->bJoystickFixed;
			if (APlayerController* PC = GetOwningPlayer())
			{
				if (AJRHUD* Hud = Cast<AJRHUD>(PC->GetHUD())) Hud->ApplyTouchSettings();
			}
		});
	Toggle(JRT(TEXT("Arah lihat atas/bawah")), JRT(TEXT("Dibalik: geser ke atas untuk melihat ke bawah.")),
		S->bInvertLook ? JRT(TEXT("DIBALIK (ketuk untuk normal)")) : JRT(TEXT("NORMAL (ketuk untuk dibalik)")),
		[S]() { S->bInvertLook = !S->bInvertLook; });
	Toggle(JRT(TEXT("Daftar misi")), JRT(TEXT("Ringkas: hanya satu baris di pojok kiri atas agar layar lebih lega.")),
		S->bMissionsCompact ? JRT(TEXT("RINGKAS (ketuk untuk lengkap)")) : JRT(TEXT("LENGKAP (ketuk untuk ringkas)")),
		[S]() { S->bMissionsCompact = !S->bMissionsCompact; });
	Toggle(JRT(TEXT("Notifikasi")), JRT(TEXT("Sembunyikan notifikasi kanan atas; yang tersisa hanya label jumlahnya. Bisa juga dengan mengetuk label NOTIFIKASI.")),
		S->bToastsHidden ? JRT(TEXT("DISEMBUNYIKAN (ketuk untuk tampilkan)")) : JRT(TEXT("DITAMPILKAN (ketuk untuk sembunyikan)")),
		[S]() { S->bToastsHidden = !S->bToastsHidden; });
	AJRHUD* Hud = GetOwningPlayer() ? Cast<AJRHUD>(GetOwningPlayer()->GetHUD()) : nullptr;
	if (AJRGameMode* GMN = GetWorld()->GetAuthGameMode<AJRGameMode>())
	{
		AddLine(MakeText(JRT(TEXT("Nama rental")), 14, LcdInk, true), 16.f);
		AddLine(MakeText(JRT(TEXT("Tampil di papan nama, laporan, Kartu Momen, dan Viralin.")), 11, LcdMuted), 2.f);
		AddLine(MakeButton(JRPrintf(JRT(TEXT("%s (ketuk untuk ganti)")), *GMN->RentalName), [Hud]() { if (Hud) Hud->OpenNameDialog(); }), 6.f);
	}
	if (Hud && Hud->IsTouchMode())
	{
		Toggle(JRT(TEXT("Ukuran tampilan")), JRT(TEXT("Besarkan teks dan tombol bila terlalu kecil di layar HP-mu.")),
			JRPrintf(JRT(TEXT("%s (ketuk untuk ganti)")), *JRSettings::UIScaleName(S->UIScale)),
			[S, Hud]() { S->UIScale = JRSettings::NextUIScale(S->UIScale); Hud->ApplyUIScale(); });
		Toggle(JRT(TEXT("Ukuran joystick")), JRT(TEXT("Perkecil joystick bila terlalu memenuhi layar, perbesar bila sulit dikendalikan.")),
			JRPrintf(JRT(TEXT("%s (ketuk untuk ganti)")), *JRSettings::JoystickSizeName(S->JoystickSize)),
			[S, Hud]() { S->JoystickSize = JRSettings::NextJoystickSize(S->JoystickSize); Hud->ApplyTouchSettings(); });
	}

	// Baris versi. Bila bDevMenu aktif, 7 ketukan membuka menu developer.
	AJRGameMode* GMD = GetWorld()->GetAuthGameMode<AJRGameMode>();
	FString Ver;
	if (GConfig) GConfig->GetString(TEXT("/Script/EngineSettings.GeneralProjectSettings"), TEXT("ProjectVersion"), Ver, GGameIni);
	const FString VerText = JRPrintf(JRT(TEXT("Versi %s  -  KAH Gamedev")), *Ver);
	if (!GMD || !GMD->bDevMenu)
	{
		AddLine(MakeText(VerText, 11, LcdMuted), 20.f);
		return;
	}
	AddLine(MakeButton(VerText, [this]()
	{
		if (bDevOpen) return;
		if (++DevTaps >= 7) { bDevOpen = true; Refresh(true); }
	}), 20.f);
	if (FParse::Param(FCommandLine::Get(), TEXT("jrdevopen"))) bDevOpen = true;	// uji: menu developer langsung terbuka
	if (!bDevOpen) return;

	AddLine(MakeText(JRT(TEXT("MENU DEVELOPER")), 15, LcdInk, true), 16.f);
	AddLine(MakeText(JRT(TEXT("Hanya untuk uji coba. Matikan bDevMenu sebelum rilis.")), 11, LcdMuted), 2.f);
	auto Dev = [this](const FString& Label, TFunction<void(AJRGameMode*)> Act, bool bEnabled = true)
	{
		AddLine(MakeButton(Label, [this, Act]()
		{
			if (AJRGameMode* G = GetWorld()->GetAuthGameMode<AJRGameMode>()) Act(G);
			Refresh(true);
		}, bEnabled), 6.f);
	};
	Dev(JRT(TEXT("Lompat ke Era 2 (Ruko)")), [](AJRGameMode* G) { G->DevJumpEra(2); }, GMD->Era < 2);
	Dev(JRT(TEXT("Lompat ke Era 3 (Game Center)")), [](AJRGameMode* G) { G->DevJumpEra(3); }, GMD->Era < 3);
	Dev(JRT(TEXT("Kas + Rp 5 juta")), [](AJRGameMode* G) { G->DevAddMoney(5000000.f); });
	Dev(JRT(TEXT("Naik 1 Level Juragan")), [](AJRGameMode* G) { G->DevLevelUp(); });
	Dev(JRT(TEXT("Reputasi + 20")), [](AJRGameMode* G) { G->DevAddRep(20.f); });
}

void UJRPhoneWidget::FillStaff(AJRGameMode* GM)
{
	AddLine(MakeText(TEXT("KARYAWAN"), 15, LcdInk, true), 22.f);
	if (GM->Era < 2)
	{
		AddLine(MakeText(JRT(TEXT("Karyawan bisa direkrut setelah pindah ke ruko.")), 11, LcdMuted), 2.f);
		return;
	}
	AddLine(MakeText(JRT(TEXT("Gaji dipotong setiap toko tutup.")), 11, LcdMuted), 2.f);
	for (int32 i = 0; i < (int32)EJRStaff::Count; ++i)
	{
		const EJRStaff S = (EJRStaff)i;
		const bool bHired = GM->HasStaff(S);
		AddLine(MakeText(JRPrintf(JRT(TEXT("%s  (%s/hari)%s")), AJRGameMode::StaffName(S), *JRFormatRp(AJRGameMode::StaffWage(S)), bHired ? JRT(TEXT("  - BEKERJA")) : TEXT("")), 14, LcdInk, true), 12.f);
		AddLine(MakeText(AJRGameMode::StaffDesc(S), 11, LcdMuted), 2.f);
		AddLine(MakeButton(bHired ? JRT(TEXT("Berhentikan")) : JRT(TEXT("Rekrut")), [this, S]()
		{
			if (AJRGameMode* G = GetWorld()->GetAuthGameMode<AJRGameMode>()) G->ToggleStaff(S);
			Refresh(true);
		}), 6.f);
	}
}

void UJRPhoneWidget::FillHariIni(AJRGameMode* GM)
{
	const FJRDayStats& S = GM->GetStats();
	const FString Lines[] = {
		JRPrintf(JRT(TEXT("HARI %d")), GM->Day),
		JRPrintf(JRT(TEXT("Pelanggan datang: %d")), S.Customers),
		JRPrintf(JRT(TEXT("Pemasukan: %s")), *JRFormatRp(S.Income)),
		JRPrintf(JRT(TEXT("Belanja bahan kantin: %s")), *JRFormatRp(S.Stock)),
		JRPrintf(JRT(TEXT("Listrik sejauh ini: %s")), *JRFormatRp(S.Elec)),
		JRPrintf(JRT(TEXT("Kabur tanpa bayar: %s")), *JRFormatRp(S.Kabur)),
		JRPrintf(JRT(TEXT("Piutang di buku utang: %s")), *JRFormatRp(GM->TotalDebt())),
		JRPrintf(JRT(TEXT("Reputasi: %d")), FMath::RoundToInt(GM->Rep)),
		JRPrintf(JRT(TEXT("Level Juragan %d  (XP %d)")), GM->JuraganLevel(), GM->Xp),
		JRPrintf(JRT(TEXT("Daya: %d / %d VA")), GM->PowerVA, GM->CapVA),
		// Target sesuai era: Gerbang 1 (garasi), Gerbang 2 (ruko), Juragan Sejati (Game Center, sudah lewat semua gerbang)
		GM->Era == 1 ? FString(JRT(TEXT("Target Gerbang 1: Rp 600.000 dan reputasi 40.")))
			: GM->Era == 2 ? FString(JRT(TEXT("Target Gerbang 2: Rp 3 juta, reputasi 60, 10 unit.")))
			: GM->Money >= 10000000.f && GM->Rep >= 85.f ? FString(JRT(TEXT("Juragan Sejati tercapai! Lanjut wujudkan impian di HP > Toko.")))
			: FString(JRT(TEXT("Target akhir Juragan Sejati: Rp 10 juta dan reputasi 85."))),
		FString::Join(GM->SagaInfoLines(), TEXT("\n")),	// babak lanjutan (kosong sebelum Juragan Sejati)
	};
	const int32 N = UE_ARRAY_COUNT(Lines);
	if (InfoLines.Num() != N)
	{
		InfoLines.Reset();
		for (int32 i = 0; i < N; ++i)
		{
			UTextBlock* T = MakeText(Lines[i], i == 0 ? 15 : 13, LcdInk, i == 0);
			AddLine(T, i == 0 ? 0.f : (i == N - 1 ? 18.f : 8.f));
			InfoLines.Add(T);
		}
		// Lencana dan ending (progres per pemain); dibangun sekali saat tab dibuka
		const TArray<FString> Badge = AJRGameMode::BadgeLines();
		for (int32 i = 0; i < Badge.Num(); ++i)
		{
			const bool bHead = Badge[i].StartsWith(TEXT("LENCANA")) || Badge[i].StartsWith(TEXT("ENDING")) || Badge[i].StartsWith(TEXT("BADGES")) || Badge[i].StartsWith(TEXT("ENDINGS"));
			UTextBlock* T = MakeText(Badge[i], bHead ? 14 : 12, Badge[i].StartsWith(TEXT("[v]")) || bHead ? LcdInk : LcdInk.CopyWithNewOpacity(0.55f), bHead);
			T->SetAutoWrapText(true);
			AddLine(T, bHead ? 18.f : 4.f);
		}
		return;
	}
	for (int32 i = 0; i < N; ++i) InfoLines[i]->SetText(FText::FromString(Lines[i]));
}

void UJRPhoneWidget::FillTim(AJRGameMode* GM)
{
	GM->SyncTeamArrays();
	const TCHAR* Tiers[] = { TEXT("Liga Kota"), TEXT("Liga Provinsi"), TEXT("Liga Nasional"), TEXT("Juara Nasional") };	// JRNOWRAP diterjemahkan saat ditampilkan
	AddLine(MakeText(JRT(TEXT("TIM ESPORTS")), 15, LcdInk, true), 0.f);
	const int32 Tier = FMath::Clamp(GM->LeagueTier, 0, 3);
	AddLine(MakeText(Tier >= 3 ? JRPrintf(JRT(TEXT("%s! Piala: %d, Juragan Cup: %d")), JRT(Tiers[3]), GM->Trophies, GM->CupWins)
		: JRPrintf(JRT(TEXT("%s: menang %d/3, piala %d. Laga tiap Sabtu.")), JRT(Tiers[Tier]), GM->LeagueWins, GM->Trophies), 13, LcdInk), 2.f);
	if (GM->RivalTeam >= 0) AddLine(MakeText(JRPrintf(JRT(TEXT("Rival: %s")), *AJRGameMode::OppName(GM->RivalTeam)), 12, LcdInk), 2.f);
	if (!GM->LastScore.IsEmpty()) AddLine(MakeText(JRPrintf(JRT(TEXT("Laga terakhir: %s")), *GM->LastScore), 11, LcdMuted), 2.f);
	if (GM->CupPending > 0) AddLine(MakeText(JRPrintf(JRT(TEXT("Juragan Cup %d tim digelar hari Minggu")), GM->CupPending), 11, LcdMuted), 2.f);

	// Aksi harian
	AddLine(MakeText(JRT(TEXT("LATIHAN HARI INI")), 15, LcdInk, true), 16.f);
	const bool bDone = GM->TrainDay == GM->Day;
	AddLine(MakeText(bDone ? FString(JRT(TEXT("Sudah diatur untuk hari ini.")))
		: FString(JRT(TEXT("Intensif: kemampuan +1,5, lelah +20. Santai: lelah -30, semangat +10."))), 11, LcdMuted), 2.f);
	AddLine(MakeButton(JRPrintf(JRT(TEXT("Latihan intensif %s")), *JRFormatRp(200000)), [this]()
	{
		if (AJRGameMode* G = GetWorld()->GetAuthGameMode<AJRGameMode>()) G->TrainTeam(true);
		Refresh(true);
	}, !bDone && GM->Money >= 200000.f && GM->TeamName.Num() > 0), 6.f);
	AddLine(MakeButton(JRPrintf(JRT(TEXT("Hari santai %s")), *JRFormatRp(100000)), [this]()
	{
		if (AJRGameMode* G = GetWorld()->GetAuthGameMode<AJRGameMode>()) G->TrainTeam(false);
		Refresh(true);
	}, !bDone && GM->Money >= 100000.f && GM->TeamName.Num() > 0), 6.f);

	// Roster
	AddLine(MakeText(JRPrintf(JRT(TEXT("ROSTER %d/7")), GM->TeamName.Num()), 15, LcdInk, true), 16.f);
	if (GM->TeamName.Num() == 0) AddLine(MakeText(JRT(TEXT("Belum ada pemain. Pelanggan setia akan melamar tiap beberapa hari.")), 11, LcdMuted), 2.f);
	const TArray<int32> Main = GM->PickLineup(0, -1);
	for (int32 i = 0; i < GM->TeamName.Num(); ++i)
	{
		const bool bStarter = Main.Contains(i);
		AddLine(MakeText(AJRGameMode::PlayerName(GM->TeamName[i]) + (bStarter ? JRT(TEXT("  (inti)")) : JRT(TEXT("  (cadangan)"))), 13, LcdInk, true), 12.f);
		const float Fat = GM->TeamFatigue[i];
		AddLine(MakeText(JRPrintf(JRT(TEXT("Kemampuan %d, jago %s, semangat %d, lelah %d")), FMath::RoundToInt(GM->TeamSkill[i]), *AJRGameMode::GameName(GM->TeamSpec[i]),
			FMath::RoundToInt(GM->TeamMorale[i]), FMath::RoundToInt(Fat)) + (Fat >= 50.f ? JRT(TEXT(" (perlu istirahat)")) : TEXT("")), 11, LcdInk), 2.f);
		AddLine(MakeText(JRPrintf(JRT(TEXT("Gaji %s per minggu")), *JRFormatRp(GM->TeamWage[i])), 11, LcdMuted), 2.f);
		AddLine(MakeButton(JRT(TEXT("Lepas dari tim")), [this, i]()
		{
			if (AJRGameMode* G = GetWorld()->GetAuthGameMode<AJRGameMode>()) G->ReleasePlayer(i);
			Refresh(true);
		}), 4.f);
	}
}
