// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "ProtoNonPlayerController.generated.h"

class AProtoCharacter;
class UProtoBehaviorComponent;
class UAnimMontage;
class UProtoWeaponData;

UENUM(BlueprintType)
enum class EProtoNonPlayerBehaviorState : uint8
{
	Idle,
	Warning,
	Searching,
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

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior|Perception")
	bool CanSeeBehaviorTarget(AActor* CandidateActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior|Perception")
	bool CanSenseBehaviorTarget(AActor* CandidateActor) const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	AProtoCharacter* GetCurrentBehaviorTarget() const { return CurrentBehaviorTarget.Get(); }

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior")
	EProtoNonPlayerBehaviorState GetBehaviorState() const { return BehaviorState; }

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Behavior")
	void NotifyDamagedByActor(AActor* DamageSourceActor);

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Behavior")
	void NotifyCrimeAttackTarget(AActor* CriminalActor);

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Behavior")
	void NotifyCrimeWarningTarget(AActor* CriminalActor);

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Behavior")
	void NotifyCrimeFleeTarget(AActor* CriminalActor);

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Behavior")
	void NotifyIntimidationFleeTarget(AActor* IntimidatingActor, float FleeSeconds);

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Behavior")
	void StopBehaviorMovementForSeconds(float StopSeconds);

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Behavior")
	void NotifyAllyTarget(AProtoCharacter* AllyCharacter, AActor* ThreatActor);

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Behavior")
	void RestoreHostilePlayerMemory(const FVector& SavedLastKnownTargetLocation, EProtoNonPlayerBehaviorState SavedBehaviorState);

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Behavior")
	void SetBehaviorBrainPaused(bool bPaused);

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior|Save")
	bool HasHostilePlayerMemory() const;

	UFUNCTION(BlueprintPure, Category="Proto|NonPlayer|Behavior|Save")
	FVector GetLastKnownTargetLocation() const { return LastKnownTargetLocation; }

	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Combat", meta=(ClampMin="0"))
	bool ApplyRangedAttackToCurrentTarget(float DamageMultiplier = 1.f);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true"))
	bool bEnableBehaviorBrain = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior|Debug", meta=(AllowPrivateAccess="true"))
	bool bLogMovementRequests = false;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true"))
	bool bBehaviorBrainPaused = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.05"))
	float BehaviorThinkInterval = 0.25f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float HoldDistanceTolerance = 75.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior|Movement", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float MoveCommandMinInterval = 0.75f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior|Movement", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float MoveDestinationUpdateTolerance = 150.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float FleeDistance = 900.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float FleeAcceptanceRadius = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float DamagedThreatMemoryTime = 12.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float AllyAlertRepeatInterval = 2.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float WarningRepeatInterval = 3.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Combat", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float UnarmedAttackRange = 150.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Combat", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float CombatAttackRangeTolerance = 50.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Combat", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float WeaponConditionLossPerAttack = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|NonPlayer|Combat", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float CombatFacingRotationSpeed = 720.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true"))
	EProtoNonPlayerBehaviorState BehaviorState = EProtoNonPlayerBehaviorState::Idle;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Behavior", meta=(AllowPrivateAccess="true"))
	TWeakObjectPtr<AProtoCharacter> CurrentBehaviorTarget;

	float TimeUntilNextBehaviorThink = 0.f;
	float LastDamagedThreatTime = -1000.f;
	float LastSeenTargetTime = -1000.f;
	float SearchStartTime = -1000.f;
	float LastAttackTime = -1000.f;
	float LastCombatRepositionTime = -1000.f;
	float LastAllyAlertTime = -1000.f;
	float LastMoveCommandTime = -1000.f;
	float LastWarningTime = -1000.f;
	float ForcedFleeEndTime = -1000.f;
	float MovementStoppedUntilTime = -1000.f;
	int32 NextDefaultAttackMontageIndex = 0;
	bool bPropagatingAllyAlert = false;
	bool bLastMoveCommandWasActor = false;
	FVector LastKnownTargetLocation = FVector::ZeroVector;
	FVector LastMoveGoalLocation = FVector::ZeroVector;
	TWeakObjectPtr<AActor> LastMoveGoalActor;
	FTimerHandle BehaviorBrainTimerHandle;

	void HandleBehaviorBrainTimer();
	void UpdateBehaviorBrain(float DeltaTime);
	AProtoCharacter* FindBestBehaviorTarget() const;
	void HandleBehaviorTarget(AProtoCharacter* TargetCharacter);
	bool IsForcedFleeActive() const;
	bool IsBehaviorMovementStopped() const;
	void SetBehaviorState(EProtoNonPlayerBehaviorState NewBehaviorState);
	void MarkTargetSeen(AProtoCharacter* TargetCharacter);
	void AlertNearbyAllies(AProtoCharacter* ThreatCharacter);
	void ClearBehaviorTargetAndMovement();
	bool HasRecentSightMemory() const;
	bool SearchLastKnownTargetLocation();
	void MoveAwayFromActor(AActor* ThreatActor);
	bool MoveToCombatDistance(AProtoCharacter* TargetCharacter, const UProtoWeaponData* WeaponData);
	bool RequestMoveToActor(AActor* GoalActor, float AcceptanceRadius);
	bool RequestMoveToLocation(const FVector& GoalLocation, float AcceptanceRadius, bool bForce = false);
	bool ShouldIssueMoveCommandToActor(AActor* GoalActor) const;
	bool ShouldIssueMoveCommandToLocation(const FVector& GoalLocation, bool bForce) const;
	void ClearCachedMoveCommand();
	void HandleWarningTarget(AProtoCharacter* TargetCharacter);
	bool MoveToRangedCombatSpacing(AProtoCharacter* TargetCharacter);
	bool IsCurrentTargetRecentDamagedThreat(AActor* CandidateActor) const;
	float GetEffectiveDetectionRadiusForActor(AActor* CandidateActor) const;
	int32 GetCandidateStealthTalentValue(AActor* CandidateActor) const;
	bool IsStealthedActorInsideDetectionCone(AActor* CandidateActor) const;
	void UpdatePlayerDetectionStatus(AProtoCharacter* TargetCharacter, bool bCanSenseTarget);
	void UpdateObservedPlayerDetectionStatus();
	float GetAttackRangeForTarget(AProtoCharacter* TargetCharacter) const;
	float GetDesiredCombatDistance(AProtoCharacter* TargetCharacter, const UProtoWeaponData* WeaponData) const;
	bool ShouldBackpedalFromTarget(AProtoCharacter* TargetCharacter, const UProtoWeaponData* WeaponData) const;
	bool ShouldApproachTarget(AProtoCharacter* TargetCharacter, const UProtoWeaponData* WeaponData) const;
	float GetAttackRateMultiplier() const;
	bool IsTargetInAttackRange(AProtoCharacter* TargetCharacter) const;
	void FaceBehaviorTarget(AProtoCharacter* TargetCharacter) const;
	bool IsRangedWeapon(const UProtoWeaponData* WeaponData) const;
	UAnimMontage* GetAttackMontage(const UProtoWeaponData* WeaponData) const;
	float GetAttackMontagePlayRate(const UProtoWeaponData* WeaponData, const UAnimMontage* AttackMontage) const;
	bool PlayAttackMontage(const UProtoWeaponData* WeaponData);
	bool ApplyWeaponDamageToTarget(AProtoCharacter* TargetCharacter, const UProtoWeaponData* WeaponData, float DamageMultiplier, float& OutFinalDamage) const;
	bool TryAttackTarget(AProtoCharacter* TargetCharacter);
};
