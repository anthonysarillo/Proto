// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Data/Items/ProtoItemData.h"
#include "Types/ProtoAnimationTypes.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoWeaponData.generated.h"

class UAnimMontage;

UCLASS(BlueprintType)
class PROTO_API UProtoWeaponData : public UProtoItemData
{
	GENERATED_BODY()

public:
	UProtoWeaponData();
	
	virtual TArray<FText> ValidateData() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation")
	EProtoPlayerWeaponAnimType WeaponAnimType = EProtoPlayerWeaponAnimType::Unarmed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon")
	EProtoWeaponItemType WeaponItemType = EProtoWeaponItemType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Explosive")
	EProtoExplosiveWeaponItemType ExplosiveWeaponItemType = EProtoExplosiveWeaponItemType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Explosive")
	EProtoExplosiveWeaponExplosionType ExplosiveWeaponExplosionType = EProtoExplosiveWeaponExplosionType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Ammo")
	EProtoAmmoItemType AmmoItemType = EProtoAmmoItemType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Condition", meta=(ClampMin="0"))
	float MaxCondition = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Condition", meta=(ClampMin="0"))
	float StartingCondition = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FName HolsteredSocketName = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FTransform HolsteredRelativeTransform = FTransform::Identity;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FName ReadySocketName = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FTransform ReadyRelativeTransform = FTransform::Identity;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation")
	TObjectPtr<UAnimMontage> DrawWeaponMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation", meta=(ClampMin="0.01"))
	float DrawWeaponMontagePlayRate = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation")
	TObjectPtr<UAnimMontage> HolsterWeaponMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation", meta=(ClampMin="0.01"))
	float HolsterWeaponMontagePlayRate = 1.f;
};
