// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Combat/ProtoDamageTypes.h"
#include "Data/Items/ProtoItemData.h"
#include "GameplayEffect.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoProvisionData.generated.h"

class UProtoTalentData;

USTRUCT(BlueprintType)
struct FProtoProvisionHumanEffect
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects")
	EProtoHumanAttribute HumanAttribute = EProtoHumanAttribute::Heart;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects")
	int32 ModifierDelta = 0;
};

USTRUCT(BlueprintType)
struct FProtoProvisionTalentEffect
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects")
	TObjectPtr<UProtoTalentData> TalentData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects")
	int32 ValueDelta = 0;
};

USTRUCT(BlueprintType)
struct FProtoProvisionBodyPartEffect
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects")
	EProtoBodyPart BodyPart = EProtoBodyPart::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects", meta=(ClampMin="0"))
	float RestoreAmount = 0.f;
};

UCLASS(BlueprintType)
class PROTO_API UProtoProvisionData : public UProtoItemData
{
	GENERATED_BODY()

public:
	UProtoProvisionData();

	virtual TArray<FText> ValidateData() const override;

	UFUNCTION(BlueprintPure, Category="Proto|Provision")
	FText MakeUseEffectText() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision")
	EProtoProvisionItemType ProvisionItemType = EProtoProvisionItemType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Specialty")
	EProtoProvisionMenderType MenderType = EProtoProvisionMenderType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Specialty")
	bool bIsFirstAidKit = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Use")
	float HealthDelta = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Use")
	float HungerDelta = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Use")
	float ThirstDelta = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Use")
	float ExhaustionDelta = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects")
	TArray<FProtoProvisionHumanEffect> HumanEffects;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects")
	TArray<FProtoProvisionTalentEffect> TalentEffects;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects", meta=(ClampMin="0"))
	float AllBodyPartsRestoreAmount = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects")
	TArray<FProtoProvisionBodyPartEffect> BodyPartEffects;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects", meta=(ClampMin="0"))
	float EffectDurationSeconds = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects")
	TArray<TSubclassOf<UGameplayEffect>> GameplayEffects;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Effects", meta=(ClampMin="1"))
	float GameplayEffectLevel = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Dependency")
	bool bCanCauseDependency = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Dependency", meta=(EditCondition="bCanCauseDependency", ClampMin="0", ClampMax="1"))
	float DependencyChance = 0.1f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Dependency", meta=(EditCondition="bCanCauseDependency", ClampMin="0"))
	float WithdrawalStartsAfterSeconds = 86400.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Dependency", meta=(EditCondition="bCanCauseDependency"))
	TArray<FProtoProvisionHumanEffect> WithdrawalHumanEffects;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Dependency", meta=(EditCondition="bCanCauseDependency"))
	TArray<FProtoProvisionTalentEffect> WithdrawalTalentEffects;
};
