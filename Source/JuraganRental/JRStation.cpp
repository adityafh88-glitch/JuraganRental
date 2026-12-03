#include "JRStation.h"
#include "JRLang.h"
#include "UObject/StrongObjectPtr.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Components/TextRenderComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "JRBlockout.h"
#include "JRCustomer.h"
#include "JRSound.h"
#include "Components/AudioComponent.h"
#include "JRGameMode.h"

using namespace JRBlockout;

AJRStation::AJRStation()
{
	PrimaryActorTick.bCanEverTick = true;
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Root->SetMobility(EComponentMobility::Movable);
	RootComponent = Root;

	Label = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Label"));
	Label->SetupAttachment(Root);
	Label->SetHorizontalAlignment(EHTA_Center);
	Label->SetVerticalAlignment(EVRTA_TextCenter);
	Label->SetWorldSize(22.f);
	Label->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AJRStation::Setup(EJRUnitType InType, int32 InIndex)
{
	Type = InType;
	Index = InIndex;
	DisplayName = FString::Printf(TEXT("%s %d"), Type == EJRUnitType::PS ? TEXT("TV") : Type == EJRUnitType::VIP ? TEXT("VIP") : TEXT("PC"), Index + 1);

	// Sumbu lokal: +X menghadap ke dalam ruangan (ke arah pelanggan).
	ScreenMat = MakeColorMat(this, Hex(0x0d0f12));
	if (Type == EJRUnitType::VIP)
	{
		// Booth VIP: lemari TV, TV layar datar besar, konsol, sofa merah anggur
		AddProp(this, Root, TEXT("SM_Meja_TV"), FVector(0, 0, 0));
		AddPart(this, Root, EShape::Cube, FVector(8, 150, 88), FVector(-6, 0, 108), Hex(0x15161a));
		UStaticMeshComponent* Panel = AddPart(this, Root, EShape::Cube, FVector(2, 140, 78), FVector(-1, 0, 108), Hex(0x0d0f12), false);
		Panel->SetMaterial(0, ScreenMat);
		OldBox = AddProp(this, Root, TEXT("SM_Konsol_PlayStasiun"), FVector(0, 16.5f, 28.5f));
		const FLinearColor Sofa = Hex(0x6e1f2b);
		Seat = AddPart(this, Root, EShape::Cube, FVector(80, 170, 42), FVector(SeatDistance() + 8, 0, 21), Sofa);
		AddPart(this, Root, EShape::Cube, FVector(24, 170, 70), FVector(SeatDistance() + 52, 0, 55), Sofa);
		for (float Y : { -92.f, 92.f }) AddPart(this, Root, EShape::Cube, FVector(80, 16, 58), FVector(SeatDistance() + 8, Y, 29), Hex(0x5a1823));
		AddProp(this, Root, TEXT("SM_Stik"), FVector(SeatDistance() - 30, 40, 44), 160.f, false);
		AddProp(this, Root, TEXT("SM_Karpet"), FVector(SeatDistance() - 60, 0, 0), 0.f, false);
		Label->SetRelativeLocation(FVector(0, 0, 175));
	}
	else if (Type == EJRUnitType::PS)
	{
		AddProp(this, Root, TEXT("SM_Meja_TV"), FVector(0, 0, 0));
		UStaticMeshComponent* Tv = AddProp(this, Root, TEXT("SM_TV_Tabung"), FVector(-4, 0, 50));
		Tv->SetMaterialByName(TEXT("M_TV_Screen"), ScreenMat);
		OldScreen = Tv;
		OldBox = AddProp(this, Root, TEXT("SM_Konsol_PlayStasiun"), FVector(0, 16.5f, 28.5f));
		Seat = AddProp(this, Root, TEXT("SM_Karpet"), FVector(SeatDistance(), 0, 0), 0.f, false);
		AddProp(this, Root, TEXT("SM_Stik"), FVector(SeatDistance() - 45, 45, 2), 160.f, false);
		Label->SetRelativeLocation(FVector(0, 0, 140));
	}
	else
	{
		AddProp(this, Root, TEXT("SM_Meja_Warnet"), FVector(0, 0, 0));
		UStaticMeshComponent* Monitor = AddProp(this, Root, TEXT("SM_Monitor_CRT"), FVector(-8, 0, 75));
		Monitor->SetMaterialByName(TEXT("M_TV_Screen"), ScreenMat);
		OldScreen = Monitor;
		OldBox = AddProp(this, Root, TEXT("SM_CPU"), FVector(-5, 30, 0));
		AddProp(this, Root, TEXT("SM_Keyboard"), FVector(18, 0, 75), 0.f, false);
		AddProp(this, Root, TEXT("SM_Mouse"), FVector(16, 30, 75), 0.f, false);
		Seat = AddProp(this, Root, TEXT("SM_Kursi_Plastik"), FVector(SeatDistance(), 0, 0), 180.f, false); // menghadap meja
		AddProp(this, Root, TEXT("SM_Sekat_Bilik"), FVector(30, 112, 0));
		Label->SetRelativeLocation(FVector(0, 0, 165));
	}
}

void AJRStation::ApplySeatTier(int32 Tier)
{
	if (Tier == SeatTier || !Seat || Type == EJRUnitType::VIP) return;	// sofa VIP sudah nyaman
	SeatTier = Tier;
	static TStrongObjectPtr<UStaticMesh> CubeRef(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
	UStaticMesh* Cube = CubeRef.Get();
	if (Tier <= 0)
	{
		if (SeatExtra) SeatExtra->SetVisibility(false);
		return;
	}
	if (!SeatExtra && Cube)
	{
		SeatExtra = NewObject<UStaticMeshComponent>(this);
		SeatExtra->SetupAttachment(Root);
		SeatExtra->SetStaticMesh(Cube);
		SeatExtra->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		SeatExtra->RegisterComponent();
	}
	if (!SeatExtra) return;
	SeatExtra->SetVisibility(true);
	const bool bGaming = Tier >= 2;
	const FLinearColor Col = bGaming ? FLinearColor(0.75f, 0.08f, 0.08f) : FLinearColor(0.15f, 0.3f, 0.65f);
	SeatExtra->SetMaterial(0, MakeColorMat(this, Col));
	if (Type == EJRUnitType::PS)
	{
		// Bantal duduk (empuk) atau bean bag (gaming) di atas karpet
		SeatExtra->SetRelativeLocation(FVector(SeatDistance() + 10.f, 0.f, bGaming ? 12.f : 4.f));
		SeatExtra->SetRelativeScale3D(bGaming ? FVector(0.7f, 0.7f, 0.25f) : FVector(0.5f, 0.5f, 0.08f));
	}
	else
	{
		// Sandaran tinggi di belakang kursi (busa: biru, gaming: merah)
		SeatExtra->SetRelativeLocation(FVector(SeatDistance() + 22.f, 0.f, bGaming ? 85.f : 70.f));
		SeatExtra->SetRelativeScale3D(bGaming ? FVector(0.08f, 0.48f, 0.75f) : FVector(0.07f, 0.42f, 0.45f));
	}
}

void AJRStation::ApplyUpLevel(int32 Level)
{
	UpLevel = FMath::Clamp(Level, 1, 5);

	// Lis LED di kaki meja/sofa: hijau (Lv 2), biru (3), ungu (4), emas (5)
	static const uint32 LedCol[] = { 0x000000, 0x3ccf6e, 0x3a8dff, 0xb04cff, 0xffc23d };
	if (UpLevel >= 2)
	{
		const FLinearColor Col = Hex(LedCol[UpLevel - 1]);
		if (!Led)
		{
			const bool bVip = Type == EJRUnitType::VIP;
			Led = AddPart(this, Root, EShape::Cube, bVip ? FVector(4, 170, 4) : FVector(4, 104, 4),
				bVip ? FVector(SeatDistance() + 50, 0, 3) : FVector(Type == EJRUnitType::PC ? 34.f : 26.f, 0, 3), Col, false);
		}
		else Paint(Led, Col);
		Led->SetVisibility(true);
	}
	else if (Led) Led->SetVisibility(false);

	// Layar datar: TV LED untuk PS mulai Lv 2 (makin besar tiap level), monitor LCD untuk PC mulai Lv 4.
	for (UStaticMeshComponent* P : FlatParts) if (P) P->DestroyComponent();
	FlatParts.Reset();
	if (OldBox) OldBox->SetVisibility(!bGen4Look);
	if (bGen4Look)
	{
		// Model Blender (Tools/blender_arena_props.py): PS4 + TV datar, PC gaming RGB + monitor gaming
		if (OldScreen) OldScreen->SetVisibility(false);
		if (Type == EJRUnitType::PC)
		{
			FlatParts.Add(AddProp(this, Root, TEXT("SM_PC_Gaming"), FVector(-5, 32, 0), 0.f, false));
			UStaticMeshComponent* Mon = AddProp(this, Root, TEXT("SM_Monitor_Gaming"), FVector(-10, 0, 75), 0.f, false);
			Mon->SetMaterialByName(TEXT("M_TV_Screen"), ScreenMat);
			FlatParts.Add(Mon);
		}
		else
		{
			FlatParts.Add(AddProp(this, Root, TEXT("SM_PS4"), FVector(0, 16.5f, 28.5f), 0.f, false));
			if (Type == EJRUnitType::PS)
			{
				UStaticMeshComponent* Tv = AddProp(this, Root, TEXT("SM_TV_Datar"), FVector(-8, 0, 50), 0.f, false);
				Tv->SetMaterialByName(TEXT("M_TV_Screen"), ScreenMat);
				FlatParts.Add(Tv);
			}
		}
		return;
	}
	const bool bFlat = (Type == EJRUnitType::PS && (UpLevel >= 2 || bGen4Look)) || (Type == EJRUnitType::PC && (UpLevel >= 4 || bGen4Look));
	if (OldScreen) OldScreen->SetVisibility(!bFlat);
	if (!bFlat) return;
	if (Type == EJRUnitType::PS)
	{
		const float W = (bGen4Look ? 100.f : 74.f) + (UpLevel - 2) * 12.f, H = W * 0.58f, Z = 56.f + H / 2.f;
		FlatParts.Add(AddPart(this, Root, EShape::Cube, FVector(16, 30, 4), FVector(-6, 0, 52), Hex(0x15161a), false));	// kaki
		FlatParts.Add(AddPart(this, Root, EShape::Cube, FVector(5, W, H), FVector(-8, 0, Z), Hex(0x15161a), false));		// bingkai
		UStaticMeshComponent* Panel = AddPart(this, Root, EShape::Cube, FVector(2, W - 6.f, H - 6.f), FVector(-5, 0, Z), Hex(0x0d0f12), false);
		Panel->SetMaterial(0, ScreenMat);
		FlatParts.Add(Panel);
	}
	else
	{
		const float W = bGen4Look ? 76.f : UpLevel >= 5 ? 66.f : 56.f, H = W * (bGen4Look ? 0.45f : 0.6f), Z = 84.f + H / 2.f;
		FlatParts.Add(AddPart(this, Root, EShape::Cube, FVector(14, 18, 8), FVector(-10, 0, 79), Hex(0x15161a), false));	// kaki
		FlatParts.Add(AddPart(this, Root, EShape::Cube, FVector(4, W, H), FVector(-12, 0, Z), Hex(0x15161a), false));		// bingkai
		UStaticMeshComponent* Panel = AddPart(this, Root, EShape::Cube, FVector(2, W - 5.f, H - 5.f), FVector(-9.5f, 0, Z), Hex(0x0d0f12), false);
		Panel->SetMaterial(0, ScreenMat);
		FlatParts.Add(Panel);
	}
}

void AJRStation::ApplyGen4(bool bOn)
{
	if (bOn == bGen4Look) return;
	bGen4Look = bOn;
	ApplyUpLevel(UpLevel);
}

AJRGameMode* AJRStation::GetGM() const
{
	return GetWorld() ? GetWorld()->GetAuthGameMode<AJRGameMode>() : nullptr;
}

void AJRStation::PlayActivitySound()
{
	const FVector Screen = GetActorLocation() + FVector(0, 0, 110);
	const FVector Hands = GetSeatLocation() + FVector(0, 0, 70);
	const float R = FMath::FRand();
	if (Type != EJRUnitType::PC)
	{
		if (R < 0.55f)
		{
			static const TCHAR* Klik[] = { TEXT("SFX_Stik_Klik_1"), TEXT("SFX_Stik_Klik_2"), TEXT("SFX_Stik_Klik_3") };
			JRSound::PlayNear(this, Klik[FMath::RandRange(0, 2)], Hands, 0.85f);
		}
		else if (R < 0.72f) JRSound::PlayNear(this, TEXT("SFX_TV_Tendang"), Screen, 0.75f);
		else if (R < 0.90f) JRSound::PlayNear(this, FMath::RandBool() ? TEXT("SFX_TV_Bip_1") : TEXT("SFX_TV_Bip_2"), Screen, 0.6f);
		else JRSound::PlayNear(this, TEXT("SFX_TV_Gol"), Screen, 0.7f);
	}
	else
	{
		if (R < 0.75f)
		{
			static const TCHAR* Ketik[] = { TEXT("SFX_Keyboard_1"), TEXT("SFX_Keyboard_2"), TEXT("SFX_Keyboard_3") };
			JRSound::PlayNear(this, Ketik[FMath::RandRange(0, 2)], GetActorLocation() + GetActorForwardVector() * 20.f + FVector(0, 0, 80), 0.85f);
		}
		else JRSound::PlayNear(this, TEXT("SFX_Mouse_Klik"), GetActorLocation() + FVector(0, 30, 80), 0.75f);
	}
}

FVector AJRStation::GetSeatLocation() const
{
	FVector SeatLoc = GetActorLocation() + GetActorForwardVector() * SeatDistance();
	SeatLoc.Z = GetActorLocation().Z;	// lantai tempat unit berada (0 atau lantai 2)
	return SeatLoc;
}

FRotator AJRStation::GetSeatRotation() const
{
	return FRotator(0.f, GetActorRotation().Yaw + 180.f, 0.f);
}

FJRInteraction AJRStation::GetInteraction() const
{
	FJRInteraction Out;
	const AJRGameMode* GM = GetGM();
	if (!GM)
	{
		return Out;
	}
	if (bBroken && bVirus)
	{
		Out.Kind = EJRInteractKind::Hold;
		Out.HoldTime = FixSeconds * 2.5f;
		Out.Prompt = JRPrintf(JRT(TEXT("Tahan E: install ulang %s (virus)")), *DisplayName);
	}
	else if (bBroken)
	{
		Out.Kind = EJRInteractKind::Hold;
		Out.HoldTime = FixSeconds;
		Out.Prompt = Type != EJRUnitType::PC
			? JRPrintf(JRT(TEXT("Tahan E: perbaiki stik %s")), *DisplayName)
			: JRPrintf(JRT(TEXT("Tahan E: restart %s")), *DisplayName);
	}
	else if (bPowerOff)
	{
		Out.Kind = EJRInteractKind::Press;
		Out.Prompt = JRPrintf(JRT(TEXT("Nyalakan lagi %s")), *DisplayName);
	}
	else if (Customer && Customer->State == EJRCustomerState::Playing && GM->bMcbTripped)
	{
		Out.Kind = EJRInteractKind::Info;
		Out.Prompt = JRT(TEXT("Listrik mati. Naikkan MCB di dinding kiri"));
	}
	else if (Customer && Customer->State == EJRCustomerState::Playing && Customer->bAskExtend)
	{
		Out.Kind = EJRInteractKind::Press;
		Out.Prompt = JRPrintf(JRT(TEXT("Tambah 1 jam untuk %s  (+%s)")), *Customer->DisplayName, *JRFormatRp(GM->UnitPrice(this)));
	}
	else if (Customer && Customer->State == EJRCustomerState::WaitStart)
	{
		Out.Kind = EJRInteractKind::Press;
		Out.Prompt = JRPrintf(JRT(TEXT("Nyalakan %s  (%s/jam)")), *DisplayName, *JRFormatRp(GM->UnitPrice(this)));
	}
	else if (GM->CanOfferMie(this))
	{
		Out.Kind = EJRInteractKind::Press;
		Out.Prompt = JRPrintf(JRT(TEXT("%s mi ke %s  (+%s)")), Customer->bOrder ? JRT(TEXT("Antar")) : JRT(TEXT("Tawarkan")),
			*Customer->DisplayName, *JRFormatRp(GM->MiePriceNow()));
	}
	else if (Customer && Customer->State == EJRCustomerState::Playing && Customer->bOrder)
	{
		Out.Kind = EJRInteractKind::Info;
		Out.Prompt = JRT(TEXT("Pelanggan pesan mi. Masak di kompor pojok kantin"));
	}
	return Out;
}

void AJRStation::Interact()
{
	AJRGameMode* GM = GetGM();
	if (!GM)
	{
		return;
	}
	if (bBroken)
	{
		bBroken = false;
		bVirus = false;
		GM->AddToast(JRPrintf(JRT(TEXT("%s beres!")), *DisplayName), FLinearColor(0.36f, 0.79f, 0.54f));
		GM->TutorialAdvance(AJRGameMode::TutRepair);
		GM->CountRepair();
	}
	else if (bPowerOff)
	{
		bPowerOff = false;
		GM->AddToast(JRPrintf(JRT(TEXT("%s dinyalakan lagi")), *DisplayName), FLinearColor(0.36f, 0.79f, 0.54f));
	}
	else if (Customer && Customer->State == EJRCustomerState::Playing && Customer->bAskExtend)
	{
		GM->ExtendSession(this);
	}
	else if (Customer && Customer->State == EJRCustomerState::WaitStart)
	{
		GM->StartSession(this);
	}
	else if (GM->CanOfferMie(this))
	{
		GM->DeliverMie(this);
	}
}

void AJRStation::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const AJRGameMode* GM = GetGM();
	if (!GM)
	{
		return;
	}

	const bool bPlaying = Customer && Customer->State == EJRCustomerState::Playing;
	FLinearColor ScreenColor = Hex(0x0d0f12);
	FString Text = UpLevel > 1 ? JRPrintf(JRT(TEXT("%s  Lv%d")), *DisplayName, UpLevel) : DisplayName;
	FColor TextColor(160, 165, 175);

	if (bHaunted && !Customer)
	{
		const bool bFlick = FMath::FRand() < 0.85f;
		ScreenColor = bFlick ? Hex(0x2433a8) : Hex(0x0d0f12);
		Text = HauntText.IsEmpty() ? FString(JRT(TEXT("LANJUTKAN?  (Y/N)"))) : HauntText;
		TextColor = FColor(150, 170, 255);
	}
	else if (bBroken)
	{
		ScreenColor = bVirus ? Hex(0x6a2a8a) : Hex(0x8a2a24);
		Text = DisplayName + (bVirus ? JRT(TEXT(" VIRUS")) : JRT(TEXT(" RUSAK")));
		TextColor = FColor(239, 107, 91);
	}
	else if (bPowerOff)
	{
		Text = DisplayName + JRT(TEXT(" OFF"));
		TextColor = FColor(130, 140, 160);
	}
	else if (bPlaying && GM->bMcbTripped)
	{
		Text = JRT(TEXT("MATI LISTRIK"));
		TextColor = FColor(239, 107, 91);
	}
	else if (Customer && Customer->State == EJRCustomerState::WaitStart)
	{
		ScreenColor = Hex(0x1d2440);
		Text = JRT(TEXT("NYALAKAN"));
		TextColor = FColor(95, 179, 255);
	}
	else if (bPlaying && Customer->bAskExtend)
	{
		ScreenColor = Hex(0x6a4a10);
		Text = JRT(TEXT("NAMBAH SEJAM?"));
		TextColor = FColor(255, 194, 75);
	}
	else if (bPlaying)
	{
		const bool bBlink = FMath::FloorToInt(GetWorld()->GetTimeSeconds() * 2.5f) % 2 == 0;
		ScreenColor = Type != EJRUnitType::PC ? (bBlink ? Hex(0x3a7bd5) : Hex(0x2f9e6a)) : Hex(0x6fb3ff);
		const int32 Minutes = FMath::Max(0, FMath::CeilToInt(Customer->HoursLeft * 60.f));
		Text = FString::Printf(TEXT("%d:%02d%s"), Minutes / 60, Minutes % 60, Customer->bOrder ? JRT(TEXT("  + MI")) : TEXT(""));
		TextColor = FColor(255, 194, 75);
	}

	// Bunyi aktivitas pendek dan acak selama unit dipakai (bukan musik terus-menerus).
	if (bPlaying && !GM->bMcbTripped && !bBroken && !bPowerOff && GM->IsPlaying())
	{
		ActivityTimer -= DeltaSeconds;
		if (ActivityTimer <= 0.f)
		{
			PlayActivitySound();
			ActivityTimer = Type != EJRUnitType::PC ? FMath::FRandRange(2.5f, 6.f) : FMath::FRandRange(2.f, 5.f);
		}
	}

	if (ScreenMat && !ScreenColor.Equals(LastScreenColor))
	{
		ScreenMat->SetVectorParameterValue(TEXT("Color"), ScreenColor);
		LastScreenColor = ScreenColor;
	}
	SetLabel(Label, Text, TextColor);

	// Label selalu menghadap kamera pemain.
	if (APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0))
	{
		const FVector ToCam = Cam->GetCameraLocation() - Label->GetComponentLocation();
		Label->SetWorldRotation(FRotator(0.f, ToCam.Rotation().Yaw, 0.f));
	}
}
