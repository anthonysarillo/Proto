// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/World/ProtoBehaviorData.h"
#include "ProtoBehaviorComponent.generated.h"

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoBehaviorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoBehaviorComponent();

	UFUNCTION(BlueprintCallable, Category="Proto|Behavior")
	void SetBehaviorData(UProtoBehaviorData* NewBehaviorData);

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	UProtoBehaviorData* GetBehaviorData() const { return BehaviorData; }

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	EProtoActorRole GetRole() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	EProtoAggression GetAggression() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	EProtoConfidence GetConfidence() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	EProtoAssistance GetAssistance() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	bool IsAggressive() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	bool IsVeryAggressiveOrWorse() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	bool IsFrenzied() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	bool CanFlee() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	bool CanWarn() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	bool CanAlertAllies() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	bool HelpsNobody() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	bool HelpsAllies() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior")
	bool HelpsFriendsAndAllies() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Distance")
	float GetDetectionRadius() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Distance")
	float GetAllyAlertRadius() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Distance")
	float GetPreferredCombatDistance() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Distance")
	float GetMinimumCombatDistance() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Distance")
	float GetMaximumCombatDistance() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Distance")
	float GetWarningDistance() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Perception")
	bool RequiresLineOfSightToDetect() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Perception")
	float GetLoseSightMemoryTime() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Perception")
	float GetSearchDuration() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Perception")
	float GetLineOfSightTraceHeight() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Perception")
	float GetStealthedDetectionRadiusMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Perception")
	float GetStealthTalentDetectionRadiusReductionPerPoint() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Perception")
	float GetMinimumStealthedDetectionRadius() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Perception")
	float GetStealthedDetectionHalfAngleDegrees() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Combat")
	float GetAttackRateMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Combat")
	float GetRangedAccuracy() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Combat")
	float GetMeleeAccuracy() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Combat")
	float GetCombatRepositionInterval() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Combat")
	float GetRangedBackpedalDistance() const;

	UFUNCTION(BlueprintPure, Category="Proto|Behavior|Combat")
	float GetRangedRepositionAcceptanceRadius() const;

private:
	UPROPERTY(Transient)
	TObjectPtr<UProtoBehaviorData> BehaviorData = nullptr;
};
