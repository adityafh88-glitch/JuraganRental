// Helper untuk membangun geometri greybox dari bentuk dasar engine.

#pragma once

#include "CoreMinimal.h"

class AActor;
class USceneComponent;
class UStaticMeshComponent;
class UMaterialInstanceDynamic;
class UTextRenderComponent;

namespace JRBlockout
{
	enum class EShape : uint8 { Cube, Cylinder, Sphere };

	/** Warna dari kode hex sRGB, misalnya 0x6b4a2f. */
	JURAGANRENTAL_API FLinearColor Hex(uint32 Rgb);
	/** Material warna polos yang dipakai bersama (jangan diubah parameternya; untuk warna yang berubah pakai Paint). */
	JURAGANRENTAL_API class UMaterialInterface* SharedColorMat(const FLinearColor& Color);

	/** Tambah bagian berbentuk dasar saat runtime. Size dan Center dalam cm, relatif ke Parent. */
	JURAGANRENTAL_API UStaticMeshComponent* AddPart(AActor* Owner, USceneComponent* Parent, EShape Shape,
		const FVector& Size, const FVector& Center, const FLinearColor& Color, bool bCollide = true);

	/** Ganti warna bagian. Mengembalikan material dinamis agar warna bisa diubah lagi. */
	JURAGANRENTAL_API UMaterialInstanceDynamic* Paint(UStaticMeshComponent* Part, const FLinearColor& Color);

	/** Material warna polos yang bisa diubah saat runtime (parameter "Color"). */
	JURAGANRENTAL_API UMaterialInstanceDynamic* MakeColorMat(UObject* Outer, const FLinearColor& Color);

	/**
	 * Pasang model dari /Game/Props/<Name>. Loc relatif ke Parent (cm).
	 * FaceYaw = arah hadap bagian depan model relatif terhadap actor (0 = ke +X actor).
	 */
	JURAGANRENTAL_API UStaticMeshComponent* AddProp(AActor* Owner, USceneComponent* Parent, const TCHAR* Name,
		const FVector& Loc, float FaceYaw = 0.f, bool bCollide = true);

	/**
	 * Isi label dunia (bubble pelanggan, sisa jam, MATANG!, dll.) agar mudah dibaca di HP:
	 * teks tanpa cahaya (tidak pucat di ruangan terang) di atas pelat gelap seukuran tulisan.
	 * Pelat dibuat otomatis saat pertama dipanggil. Teks kosong = label dan pelat disembunyikan.
	 */
	JURAGANRENTAL_API void SetLabel(UTextRenderComponent* Text, const FString& S, const FColor& Color);
}
