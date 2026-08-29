// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoConditionComponent.generated.h"

USTRUCT(BlueprintType)
struct FProtoSavedConditionState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition")
	float Hunger = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition")
	float Thirst = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition")
	float Exhaustion = 0.f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnProtoConditionChanged, float, Hunger, float, Thirst, float, Exhaustion);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoConditionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoConditionComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Condition")
	FOnProtoConditionChanged OnConditionChanged;

	UFUNCTION(BlueprintPure, Category="Proto|Condition")
	float GetHunger() const { return Hunger; }

	UFUNCTION(BlueprintPure, Category="Proto|Condition")
	float GetThirst() const { return Thirst; }

	UFUNCTION(BlueprintPure, Category="Proto|Condition")
	float GetExhaustion() const { return Exhaustion; }

	UFUNCTION(BlueprintPure, Category="Proto|Condition")
	float GetMaxConditionValue() const { return MaxConditionValue; }

	UFUNCTION(BlueprintPure, Category="Proto|Condition")
	float GetMovementSpeedMultiplier() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	void AddHunger(float Amount);

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	void AddThirst(float Amount);

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	void AddExhaustion(float Amount);

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	void SetConditionValues(float NewHunger, float NewThirst, float NewExhaustion);

	UFUNCTION(BlueprintCallable, Category="Proto|Condition|Time")
	void AdvanceTimeHours(float Hours, bool bSleeping);

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	FProtoSavedConditionState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Condition")
	void ApplySaveData(const FProtoSavedConditionState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition", meta=(AllowPrivateAccess="true", ClampMin="1"))
	float MaxConditionValue = 1000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float Hunger = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float Thirst = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float Exhaustion = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Tick", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float HungerPerSecond = 0.05f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Tick", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ThirstPerSecond = 0.075f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Tick", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ExhaustionPerSecond = 0.035f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Tick", meta=(AllowPrivateAccess="true", ClampMin="0.05"))
	float ConditionTickInterval = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Time", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float HungerPerWaitHour = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Time", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ThirstPerWaitHour = 14.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Time", meta=(AllowPrivateAccess="true"))
	float ExhaustionPerWaitHour = 4.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Time", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float HungerPerSleepHour = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Time", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ThirstPerSleepHour = 12.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Time", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ExhaustionRecoveryPerSleepHour = 125.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Time", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float FullRestHours = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Consequences", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float WarningThreshold = 750.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Consequences", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float CriticalThreshold = 950.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Consequences", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float PopupCooldown = 30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Consequences|Health", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float HealthDamageThreshold = 950.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Consequences|Health", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float HealthDamageInterval = 3.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Consequences|Health", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float HealthDamagePerTick = 2.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Consequences|Movement", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ExhaustionMovementPenaltyThreshold = 750.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Condition|Consequences|Movement", meta=(AllowPrivateAccess="true", ClampMin="0", ClampMax="1"))
	float ExhaustionMinimumMovementMultiplier = 0.55f;

	float LastHungerPopupTime = -1000.f;
	float LastThirstPopupTime = -1000.f;
	float LastExhaustionPopupTime = -1000.f;
	float LastHealthDamageTime = -1000.f;
	FTimerHandle ConditionTickTimerHandle;

	void HandleConditionTick();
	void ClampValues();
	void BroadcastConditionChanged();
	void EvaluateConditionConsequences();
	void ApplyConditionHealthDamage();
	void NotifyPlayerConditionMovementChanged() const;
	void QueueConditionGameplayMessage(const FText& Message) const;
	bool CanQueuePopup(float LastPopupTime) const;
};
