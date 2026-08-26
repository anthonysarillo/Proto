// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "ProtoNonPlayerController.generated.h"

class AProtoCharacter;
class UProtoBehaviorComponent;

UENUM(BlueprintType)
enum class EProtoNonPlayerBehaviorState : uint8
{
	Idle,
	Warning,
	Approaching,
	HoldingDistance,
	Attacking,
	Fleeing
};

UCLASS()
class PROTO_API AProtoNonPlayerController : public AAIController
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AProtoNonPlayerController();

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	AProtoCharacter* GetControlledProtoCharacter() const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	UProtoBehaviorComponent* GetControlledBehaviorComponent() const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	bool IsValidBehaviorTarget(AActor* CandidateActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	bool ShouldAttackActor(AActor* CandidateActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	bool ShouldWarnActor(AActor* CandidateActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	bool ShouldFleeFromActor(AActor* CandidateActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	bool ShouldAssistAgainstActor(AActor* AllyActor, AActor* ThreatActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior|Distance")
	bool IsActorInsideDetectionRadius(AActor* CandidateActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior|Distance")
	bool IsActorInsideWarningDistance(AActor* CandidateActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior|Distance")
	bool IsActorTooCloseForCombat(AActor* CandidateActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior|Distance")
	bool IsActorPastMaximumCombatDistance(AActor* CandidateActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	AProtoCharacter* GetCurrentBehaviorTarget() const { return CurrentBehaviorTarget.Get(); }

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	EProtoNonPlayerBehaviorState GetBehaviorState() const { return BehaviorState; }

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Behavior")
	void NotifyDamagedByActor(AActor* DamageSourceActor);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true"))
	bool bEnableBehaviorBrain = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.05"))
	float BehaviorThinkInterval = 0.25f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float HoldDistanceTolerance = 75.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float FleeDistance = 900.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float FleeAcceptanceRadius = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float DamagedThreatMemoryTime = 12.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Combat", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float UnarmedAttackRange = 150.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Combat", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float CombatAttackRangeTolerance = 50.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Combat", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float WeaponConditionLossPerAttack = 1.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true"))
	EProtoNonPlayerBehaviorState BehaviorState = EProtoNonPlayerBehaviorState::Idle;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true"))
	TWeakObjectPtr<AProtoCharacter> CurrentBehaviorTarget;

	float TimeUntilNextBehaviorThink = 0.f;
	float LastDamagedThreatTime = -1000.f;
	float LastAttackTime = -1000.f;

	void UpdateBehaviorBrain(float DeltaTime);
	AProtoCharacter* FindBestBehaviorTarget() const;
	void HandleBehaviorTarget(AProtoCharacter* TargetCharacter);
	void SetBehaviorState(EProtoNonPlayerBehaviorState NewBehaviorState);
	void MoveAwayFromActor(AActor* ThreatActor);
	bool IsCurrentTargetRecentDamagedThreat(AActor* CandidateActor) const;
	float GetAttackRangeForTarget(AProtoCharacter* TargetCharacter) const;
	bool IsTargetInAttackRange(AProtoCharacter* TargetCharacter) const;
	bool TryAttackTarget(AProtoCharacter* TargetCharacter);
};
