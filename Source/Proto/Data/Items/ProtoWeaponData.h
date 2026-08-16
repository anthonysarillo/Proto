// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Data/Items/ProtoItemData.h"
#include "Types/ProtoAnimationTypes.h"
#include "ProtoWeaponData.generated.h"

UCLASS(BlueprintType)
class PROTO_API UProtoWeaponData : public UProtoItemData
{
	GENERATED_BODY()

public:
	UProtoWeaponData();
	
	virtual TArray<FText> ValidateData() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation")
	EProtoPlayerWeaponAnimType WeaponAnimType = EProtoPlayerWeaponAnimType::Unarmed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FName HolsteredSocketName = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FTransform HolsteredRelativeTransform = FTransform::Identity;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FName ReadySocketName = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FTransform ReadyRelativeTransform = FTransform::Identity;
};
