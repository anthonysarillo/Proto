// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Data/Items/ProtoItemData.h"
#include "GameplayEffect.h"
#include "Types/ProtoItemTypes.h"
#include "Types/ProtoStatModifierTypes.h"
#include "ProtoArmorData.generated.h"

UCLASS(BlueprintType)
class PROTO_API UProtoArmorData : public UProtoItemData
{
	GENERATED_BODY()

public:
	UProtoArmorData();

	virtual TArray<FText> ValidateData() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor")
	EProtoArmorSlot ArmorSlot = EProtoArmorSlot::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor")
	EProtoBodyArmorType BodyArmorType = EProtoBodyArmorType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor")
	EProtoHeadwearType HeadwearType = EProtoHeadwearType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor|Defense", meta=(ClampMin="0", ClampMax="0.8"))
	float DamageResistance = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor|Defense", meta=(ClampMin="0"))
	float DamageThreshold = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor|Condition", meta=(ClampMin="0"))
	float MaxCondition = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor|Condition", meta=(ClampMin="0"))
	float StartingCondition = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor|Condition", meta=(ClampMin="0"))
	float ConditionLossPerDamagePoint = 0.02f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor|Equip Effects")
	TArray<FProtoHumanAttributeModifier> HumanModifiers;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor|Equip Effects")
	TArray<FProtoTalentModifier> TalentModifiers;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor|Equip Effects")
	TArray<TSubclassOf<UGameplayEffect>> GameplayEffects;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor|Visual")
	FName EquippedSocketName = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Armor|Visual")
	FTransform EquippedRelativeTransform = FTransform::Identity;
};
