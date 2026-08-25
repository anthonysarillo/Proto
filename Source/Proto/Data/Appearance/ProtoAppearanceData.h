// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Subsystems/ProtoCharacterCreationSubsystem.h"
#include "ProtoAppearanceData.generated.h"

class UMaterialInterface;
class USkeletalMesh;

UCLASS(BlueprintType)
class PROTO_API UProtoAppearanceData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Appearance|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance")
	FName AppearanceId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance")
	FText DisplayName = NSLOCTEXT("ProtoAppearance", "DefaultAppearanceName", "Appearance");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance")
	EProtoCharacterSex Sex = EProtoCharacterSex::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance")
	EProtoCharacterRace Race = EProtoCharacterRace::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance|Mesh")
	TObjectPtr<USkeletalMesh> CharacterMesh = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance|Skin")
	TArray<int32> SkinMaterialSlots;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance|Skin")
	TObjectPtr<UMaterialInterface> SkinMaterial = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance|Skin")
	FName SkinColorParameterName = TEXT("SkinColor");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance|Skin")
	FLinearColor SkinColor = FLinearColor::White;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance|Face")
	FName FaceId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance|Hair")
	FName HairId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Appearance|Hair")
	FLinearColor HairColor = FLinearColor::Black;
};
