// Sarillo Creative Co.


#include "ProtoNonPlayerController.h"

#include "Characters/Components/ProtoBehaviorComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Components/ProtoTribeComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/ProtoCharacter.h"
#include "Combat/ProtoDamageFunctionLibrary.h"
#include "Combat/ProtoDamageTypes.h"
#include "Data/World/ProtoBehaviorData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/World/ProtoTribeData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h"
#include "Navigation/PathFollowingComponent.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "CollisionQueryParams.h"
#include "Subsystems/ProtoWorldRegistrySubsystem.h"
#include "Templates/UnrealTemplate.h"
#include "TimerManager.h"

namespace
{
const FName Talent_Stealth(TEXT("Stealth"));

const UProtoTribeData* GetCharacterTribeData(const AProtoCharacter* Character)
{
	if (!IsValid(Character))
	{
		return nullptr;
	}

	const UProtoEnemyData* EnemyData = Character->GetCombatEnemyData();
	return IsValid(EnemyData) ? EnemyData->TribeData.Get() : nullptr;
}

FGameplayTag GetCharacterTribeTag(const AProtoCharacter* Character)
{
	if (!IsValid(Character))
	{
		return FGameplayTag();
	}

	const UProtoEnemyData* EnemyData = Character->GetCombatEnemyData();
	if (!IsValid(EnemyData))
	{
		return FGameplayTag();
	}

	if (EnemyData->TribeTag.IsValid())
	{
		return EnemyData->TribeTag;
	}

	return IsValid(EnemyData->TribeData.Get()) ? EnemyData->TribeData->TribeTag : FGameplayTag();
}

UProtoTribeComponent* GetPlayerTribeComponent(const AActor* Actor)
{
	const AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(Actor);
	if (!IsValid(ProtoPlayer))
	{
		return nullptr;
	}

	AProtoPlayerState* ProtoPlayerState = ProtoPlayer->GetPlayerState<AProtoPlayerState>();
	return IsValid(ProtoPlayerState) ? ProtoPlayerState->GetTribeComponent() : nullptr;
}

bool IsSameOrAlliedTribe(const UProtoTribeData* SourceTribe, const UProtoTribeData* OtherTribe)
{
	if (!IsValid(SourceTribe) || !IsValid(OtherTribe))
	{
		return false;
	}

	if (SourceTribe == OtherTribe)
	{
		return true;
	}

	return SourceTribe->AlliedTribes.ContainsByPredicate([OtherTribe](const TObjectPtr<UProtoTribeData>& AlliedTribe)
	{
		return AlliedTribe.Get() == OtherTribe;
	});
}

bool IsTribeHostileToTag(const UProtoTribeData* SourceTribe, FGameplayTag OtherTribeTag)
{
	return IsValid(SourceTribe)
		&& OtherTribeTag.IsValid()
		&& SourceTribe->HostileTribes.ContainsByPredicate([OtherTribeTag](const TObjectPtr<UProtoTribeData>& HostileTribe)
		{
			return IsValid(HostileTribe.Get()) && HostileTribe->TribeTag == OtherTribeTag;
		});
}

bool IsHostileTribePair(const UProtoTribeData* SourceTribe, FGameplayTag SourceTribeTag, const UProtoTribeData* OtherTribe, FGameplayTag OtherTribeTag)
{
	if (!IsValid(SourceTribe) && !IsValid(OtherTribe))
	{
		return false;
	}

	if (IsValid(SourceTribe) && IsValid(OtherTribe) && SourceTribe == OtherTribe)
	{
		return false;
	}

	return IsTribeHostileToTag(SourceTribe, OtherTribeTag)
		|| IsTribeHostileToTag(OtherTribe, SourceTribeTag);
}

bool IsTribeHostileToActor(const UProtoTribeData* SourceTribe, const AProtoCharacter* CandidateCharacter)
{
	if (!IsValid(SourceTribe) || !IsValid(CandidateCharacter))
	{
		return false;
	}

	if (UProtoTribeComponent* PlayerTribeComponent = GetPlayerTribeComponent(CandidateCharacter))
	{
		return PlayerTribeComponent->IsHostileToPlayer(SourceTribe);
	}

	return IsHostileTribePair(
		SourceTribe,
		IsValid(SourceTribe) ? SourceTribe->TribeTag : FGameplayTag(),
		GetCharacterTribeData(CandidateCharacter),
		GetCharacterTribeTag(CandidateCharacter));
}
}

// Sets default values
AProtoNonPlayerController::AProtoNonPlayerController()
{
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void AProtoNonPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			BehaviorBrainTimerHandle,
			this,
			&ThisClass::HandleBehaviorBrainTimer,
			FMath::Max(0.05f, FMath::Min(BehaviorThinkInterval, 0.25f)),
			true);
	}
}

void AProtoNonPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(BehaviorBrainTimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

AProtoCharacter* AProtoNonPlayerController::GetControlledProtoCharacter() const
{
	return Cast<AProtoCharacter>(GetPawn());
}

UProtoBehaviorComponent* AProtoNonPlayerController::GetControlledBehaviorComponent() const
{
	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	return IsValid(ControlledCharacter) ? ControlledCharacter->GetBehaviorComponent() : nullptr;
}

bool AProtoNonPlayerController::IsValidBehaviorTarget(AActor* CandidateActor) const
{
	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	const AProtoCharacter* CandidateCharacter = Cast<AProtoCharacter>(CandidateActor);
	return IsValid(ControlledCharacter)
		&& IsValid(CandidateCharacter)
		&& ControlledCharacter != CandidateCharacter
		&& !ControlledCharacter->IsDead()
		&& !CandidateCharacter->IsDead();
}

bool AProtoNonPlayerController::ShouldAttackActor(AActor* CandidateActor) const
{
	if (!IsValidBehaviorTarget(CandidateActor))
	{
		return false;
	}

	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(ControlledBehavior) || !ControlledBehavior->IsAggressive())
	{
		return false;
	}

	if (IsCurrentTargetRecentDamagedThreat(CandidateActor))
	{
		return ControlledBehavior->GetConfidence() != EProtoConfidence::Cowardly;
	}

	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	const AProtoCharacter* CandidateCharacter = Cast<AProtoCharacter>(CandidateActor);
	const UProtoTribeData* ControlledTribe = GetCharacterTribeData(ControlledCharacter);
	const UProtoTribeData* CandidateTribe = GetCharacterTribeData(CandidateCharacter);
	const FGameplayTag ControlledTribeTag = GetCharacterTribeTag(ControlledCharacter);
	const FGameplayTag CandidateTribeTag = GetCharacterTribeTag(CandidateCharacter);
	const bool bHasTribeContext = (IsValid(ControlledTribe) || ControlledTribeTag.IsValid())
		&& (IsValid(CandidateTribe) || CandidateTribeTag.IsValid() || IsValid(GetPlayerTribeComponent(CandidateCharacter)));
	if (bHasTribeContext)
	{
		if (ControlledBehavior->IsFrenzied())
		{
			return true;
		}

		const bool bHostileByTribe = IsHostileTribePair(ControlledTribe, ControlledTribeTag, CandidateTribe, CandidateTribeTag)
			|| IsTribeHostileToActor(ControlledTribe, CandidateCharacter);
		if (ControlledBehavior->IsVeryAggressiveOrWorse())
		{
			return IsValid(ControlledTribe)
				? bHostileByTribe || !IsSameOrAlliedTribe(ControlledTribe, CandidateTribe)
				: bHostileByTribe;
		}

		return bHostileByTribe;
	}

	const UProtoBehaviorComponent* CandidateBehavior = IsValid(CandidateCharacter) ? CandidateCharacter->GetBehaviorComponent() : nullptr;
	const EProtoActorRole ControlledActorRole = ControlledBehavior->GetRole();
	const EProtoActorRole CandidateActorRole = IsValid(CandidateBehavior) ? CandidateBehavior->GetRole() : EProtoActorRole::None;

	if (ControlledBehavior->IsFrenzied())
	{
		return true;
	}

	if (ControlledActorRole == EProtoActorRole::Civilian)
	{
		return false;
	}

	if (ControlledBehavior->IsVeryAggressiveOrWorse())
	{
		return CandidateActorRole != ControlledActorRole;
	}

	return CandidateActorRole == EProtoActorRole::Outlaw
		|| (ControlledActorRole == EProtoActorRole::Outlaw && CandidateActorRole != EProtoActorRole::Outlaw);
}

bool AProtoNonPlayerController::ShouldWarnActor(AActor* CandidateActor) const
{
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	return IsValidBehaviorTarget(CandidateActor)
		&& IsValid(ControlledBehavior)
		&& ControlledBehavior->CanWarn()
		&& !ControlledBehavior->IsAggressive()
		&& IsActorInsideWarningDistance(CandidateActor);
}

bool AProtoNonPlayerController::ShouldFleeFromActor(AActor* CandidateActor) const
{
	if (!IsValidBehaviorTarget(CandidateActor))
	{
		return false;
	}

	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(ControlledBehavior) || !ControlledBehavior->CanFlee())
	{
		return false;
	}

	const EProtoConfidence Confidence = ControlledBehavior->GetConfidence();
	const bool bCanAttackCandidate = ShouldAttackActor(CandidateActor);
	if (IsCurrentTargetRecentDamagedThreat(CandidateActor))
	{
		return Confidence == EProtoConfidence::Cowardly
			|| Confidence == EProtoConfidence::Cautious
			|| (Confidence == EProtoConfidence::Average && !bCanAttackCandidate);
	}

	if (!bCanAttackCandidate)
	{
		return false;
	}

	return Confidence == EProtoConfidence::Cowardly
		|| Confidence == EProtoConfidence::Cautious;
}

bool AProtoNonPlayerController::ShouldAssistAgainstActor(AActor* AllyActor, AActor* ThreatActor) const
{
	if (!IsValidBehaviorTarget(ThreatActor) || !IsValid(AllyActor) || AllyActor == GetPawn() || AllyActor == ThreatActor)
	{
		return false;
	}

	const AProtoCharacter* AllyCharacter = Cast<AProtoCharacter>(AllyActor);
	if (!IsValid(AllyCharacter) || AllyCharacter->IsDead())
	{
		return false;
	}

	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(ControlledBehavior) || ControlledBehavior->HelpsNobody())
	{
		return false;
	}

	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	const AProtoCharacter* ThreatCharacter = Cast<AProtoCharacter>(ThreatActor);
	const UProtoTribeData* ControlledTribe = GetCharacterTribeData(ControlledCharacter);
	const UProtoTribeData* AllyTribe = GetCharacterTribeData(AllyCharacter);
	const UProtoTribeData* ThreatTribe = GetCharacterTribeData(ThreatCharacter);
	const FGameplayTag ControlledTribeTag = GetCharacterTribeTag(ControlledCharacter);
	const FGameplayTag ThreatTribeTag = GetCharacterTribeTag(ThreatCharacter);
	if (IsValid(ControlledTribe) && IsValid(AllyTribe))
	{
		const bool bProtectsAlly = IsSameOrAlliedTribe(ControlledTribe, AllyTribe);
		if (!bProtectsAlly)
		{
			return false;
		}

		const bool bThreatIsHostile = IsValid(GetPlayerTribeComponent(ThreatCharacter))
			? IsTribeHostileToActor(ControlledTribe, ThreatCharacter)
			: IsHostileTribePair(ControlledTribe, ControlledTribeTag, ThreatTribe, ThreatTribeTag);

		if (ControlledBehavior->HelpsFriendsAndAllies())
		{
			return bThreatIsHostile || !IsSameOrAlliedTribe(ControlledTribe, ThreatTribe);
		}

		return bThreatIsHostile;
	}

	if (ControlledBehavior->HelpsFriendsAndAllies())
	{
		return true;
	}

	const UProtoBehaviorComponent* AllyBehavior = AllyCharacter->GetBehaviorComponent();
	return IsValid(AllyBehavior) && AllyBehavior->GetRole() == ControlledBehavior->GetRole();
}

bool AProtoNonPlayerController::IsActorInsideDetectionRadius(AActor* CandidateActor) const
{
	const AActor* ControlledActor = GetPawn();
	return IsValid(ControlledActor)
		&& IsValid(CandidateActor)
		&& FVector::DistSquared(ControlledActor->GetActorLocation(), CandidateActor->GetActorLocation())
			<= FMath::Square(GetEffectiveDetectionRadiusForActor(CandidateActor));
}

bool AProtoNonPlayerController::IsActorInsideWarningDistance(AActor* CandidateActor) const
{
	const AActor* ControlledActor = GetPawn();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	return IsValid(ControlledActor)
		&& IsValid(CandidateActor)
		&& IsValid(ControlledBehavior)
		&& FVector::DistSquared(ControlledActor->GetActorLocation(), CandidateActor->GetActorLocation())
			<= FMath::Square(ControlledBehavior->GetWarningDistance());
}

bool AProtoNonPlayerController::IsActorTooCloseForCombat(AActor* CandidateActor) const
{
	const AActor* ControlledActor = GetPawn();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	return IsValid(ControlledActor)
		&& IsValid(CandidateActor)
		&& IsValid(ControlledBehavior)
		&& FVector::DistSquared(ControlledActor->GetActorLocation(), CandidateActor->GetActorLocation())
			< FMath::Square(ControlledBehavior->GetMinimumCombatDistance());
}

bool AProtoNonPlayerController::IsActorPastMaximumCombatDistance(AActor* CandidateActor) const
{
	const AActor* ControlledActor = GetPawn();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	return IsValid(ControlledActor)
		&& IsValid(CandidateActor)
		&& IsValid(ControlledBehavior)
		&& FVector::DistSquared(ControlledActor->GetActorLocation(), CandidateActor->GetActorLocation())
			> FMath::Square(ControlledBehavior->GetMaximumCombatDistance());
}

bool AProtoNonPlayerController::CanSeeBehaviorTarget(AActor* CandidateActor) const
{
	const AActor* ControlledActor = GetPawn();
	const UWorld* World = GetWorld();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(ControlledActor) || !IsValid(CandidateActor) || !IsValid(World) || !IsValid(ControlledBehavior))
	{
		return false;
	}

	if (!IsStealthedActorInsideDetectionCone(CandidateActor))
	{
		return false;
	}

	if (!ControlledBehavior->RequiresLineOfSightToDetect())
	{
		return true;
	}

	const float TraceHeight = ControlledBehavior->GetLineOfSightTraceHeight();
	const FVector Start = ControlledActor->GetActorLocation() + FVector(0.f, 0.f, TraceHeight);
	const FVector End = CandidateActor->GetActorLocation() + FVector(0.f, 0.f, TraceHeight);

	FHitResult Hit;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ProtoNonPlayerSightTrace), false);
	QueryParams.AddIgnoredActor(ControlledActor);

	const bool bHit = World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, QueryParams);
	return !bHit || Hit.GetActor() == CandidateActor;
}

bool AProtoNonPlayerController::CanSenseBehaviorTarget(AActor* CandidateActor) const
{
	if (!IsValidBehaviorTarget(CandidateActor))
	{
		return false;
	}

	if (IsCurrentTargetRecentDamagedThreat(CandidateActor))
	{
		return true;
	}

	return IsActorInsideDetectionRadius(CandidateActor) && CanSeeBehaviorTarget(CandidateActor);
}

void AProtoNonPlayerController::NotifyDamagedByActor(AActor* DamageSourceActor)
{
	AProtoCharacter* DamageSourceCharacter = Cast<AProtoCharacter>(DamageSourceActor);
	if (!IsValidBehaviorTarget(DamageSourceCharacter))
	{
		return;
	}

	CurrentBehaviorTarget = DamageSourceCharacter;
	LastDamagedThreatTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	MarkTargetSeen(DamageSourceCharacter);
	TimeUntilNextBehaviorThink = 0.f;

	HandleBehaviorTarget(DamageSourceCharacter);
	AlertNearbyAllies(DamageSourceCharacter);

	UE_LOG(LogTemp, Log, TEXT("NonPlayer %s notified of damage threat %s."),
		*GetNameSafe(GetPawn()),
		*GetNameSafe(DamageSourceCharacter));
}

void AProtoNonPlayerController::NotifyCrimeAttackTarget(AActor* CriminalActor)
{
	AProtoCharacter* CriminalCharacter = Cast<AProtoCharacter>(CriminalActor);
	if (!IsValidBehaviorTarget(CriminalCharacter))
	{
		return;
	}

	CurrentBehaviorTarget = CriminalCharacter;
	LastDamagedThreatTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	MarkTargetSeen(CriminalCharacter);
	TimeUntilNextBehaviorThink = 0.f;

	HandleBehaviorTarget(CriminalCharacter);
	AlertNearbyAllies(CriminalCharacter);

	UE_LOG(LogTemp, Log, TEXT("NonPlayer %s attacking crime suspect %s."),
		*GetNameSafe(GetPawn()),
		*GetNameSafe(CriminalCharacter));
}

void AProtoNonPlayerController::NotifyCrimeWarningTarget(AActor* CriminalActor)
{
	AProtoCharacter* CriminalCharacter = Cast<AProtoCharacter>(CriminalActor);
	if (!IsValidBehaviorTarget(CriminalCharacter))
	{
		return;
	}

	CurrentBehaviorTarget = CriminalCharacter;
	MarkTargetSeen(CriminalCharacter);
	TimeUntilNextBehaviorThink = 0.f;
	HandleWarningTarget(CriminalCharacter);

	UE_LOG(LogTemp, Log, TEXT("NonPlayer %s warning crime suspect %s."),
		*GetNameSafe(GetPawn()),
		*GetNameSafe(CriminalCharacter));
}

void AProtoNonPlayerController::NotifyCrimeFleeTarget(AActor* CriminalActor)
{
	AProtoCharacter* CriminalCharacter = Cast<AProtoCharacter>(CriminalActor);
	if (!IsValidBehaviorTarget(CriminalCharacter))
	{
		return;
	}

	CurrentBehaviorTarget = CriminalCharacter;
	LastDamagedThreatTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	MarkTargetSeen(CriminalCharacter);
	TimeUntilNextBehaviorThink = 0.f;
	SetBehaviorState(EProtoNonPlayerBehaviorState::Fleeing);
	MoveAwayFromActor(CriminalCharacter);

	UE_LOG(LogTemp, Log, TEXT("NonPlayer %s fleeing from crime suspect %s."),
		*GetNameSafe(GetPawn()),
		*GetNameSafe(CriminalCharacter));
}

void AProtoNonPlayerController::NotifyIntimidationFleeTarget(AActor* IntimidatingActor, float FleeSeconds)
{
	AProtoCharacter* IntimidatingCharacter = Cast<AProtoCharacter>(IntimidatingActor);
	if (!IsValidBehaviorTarget(IntimidatingCharacter) || !GetWorld())
	{
		return;
	}

	CurrentBehaviorTarget = IntimidatingCharacter;
	ForcedFleeEndTime = GetWorld()->GetTimeSeconds() + FMath::Max(0.f, FleeSeconds);
	LastDamagedThreatTime = GetWorld()->GetTimeSeconds();
	MarkTargetSeen(IntimidatingCharacter);
	TimeUntilNextBehaviorThink = 0.f;
	SetBehaviorState(EProtoNonPlayerBehaviorState::Fleeing);
	MoveAwayFromActor(IntimidatingCharacter);

	UE_LOG(LogTemp, Log, TEXT("NonPlayer %s fleeing from intimidation by %s for %.2f seconds."),
		*GetNameSafe(GetPawn()),
		*GetNameSafe(IntimidatingCharacter),
		FMath::Max(0.f, FleeSeconds));
}

void AProtoNonPlayerController::NotifyAllyTarget(AProtoCharacter* AllyCharacter, AActor* ThreatActor)
{
	AProtoCharacter* ThreatCharacter = Cast<AProtoCharacter>(ThreatActor);
	if (!ShouldAssistAgainstActor(AllyCharacter, ThreatCharacter))
	{
		return;
	}

	const AActor* ControlledActor = GetPawn();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(ControlledActor) || !IsValid(ControlledBehavior) || !ControlledBehavior->CanAlertAllies())
	{
		return;
	}

	if (FVector::DistSquared(ControlledActor->GetActorLocation(), AllyCharacter->GetActorLocation())
		> FMath::Square(ControlledBehavior->GetAllyAlertRadius()))
	{
		return;
	}

	CurrentBehaviorTarget = ThreatCharacter;
	LastDamagedThreatTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	MarkTargetSeen(ThreatCharacter);
	TimeUntilNextBehaviorThink = 0.f;

	TGuardValue<bool> GuardAlert(bPropagatingAllyAlert, true);
	HandleBehaviorTarget(ThreatCharacter);

	UE_LOG(LogTemp, Log, TEXT("NonPlayer %s assisted %s against %s."),
		*GetNameSafe(GetPawn()),
		*GetNameSafe(AllyCharacter),
		*GetNameSafe(ThreatCharacter));
}

void AProtoNonPlayerController::RestoreHostilePlayerMemory(const FVector& SavedLastKnownTargetLocation, EProtoNonPlayerBehaviorState SavedBehaviorState)
{
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(ControlledBehavior) || (!ControlledBehavior->IsAggressive() && !ControlledBehavior->CanFlee()))
	{
		ClearBehaviorTargetAndMovement();
		return;
	}

	AProtoCharacter* PlayerCharacter = Cast<AProtoCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!IsValidBehaviorTarget(PlayerCharacter))
	{
		LastKnownTargetLocation = SavedLastKnownTargetLocation;
		BehaviorState = SavedBehaviorState;
		return;
	}

	CurrentBehaviorTarget = PlayerCharacter;
	LastKnownTargetLocation = SavedLastKnownTargetLocation;
	LastDamagedThreatTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	LastSeenTargetTime = LastDamagedThreatTime;
	SearchStartTime = -1000.f;
	TimeUntilNextBehaviorThink = 0.f;
	SetBehaviorState(SavedBehaviorState);
	HandleBehaviorTarget(PlayerCharacter);
}

bool AProtoNonPlayerController::HasHostilePlayerMemory() const
{
	const AProtoCharacter* TargetCharacter = CurrentBehaviorTarget.Get();
	return IsValid(TargetCharacter)
		&& TargetCharacter == Cast<AProtoCharacter>(UGameplayStatics::GetPlayerPawn(this, 0))
		&& (ShouldAttackActor(const_cast<AProtoCharacter*>(TargetCharacter))
			|| ShouldFleeFromActor(const_cast<AProtoCharacter*>(TargetCharacter))
			|| IsCurrentTargetRecentDamagedThreat(const_cast<AProtoCharacter*>(TargetCharacter)));
}

void AProtoNonPlayerController::SetBehaviorBrainPaused(bool bPaused)
{
	if (bBehaviorBrainPaused == bPaused)
	{
		return;
	}

	bBehaviorBrainPaused = bPaused;
	if (bBehaviorBrainPaused)
	{
		StopMovement();
		ClearCachedMoveCommand();
		ClearFocus(EAIFocusPriority::Gameplay);
	}
	else
	{
		TimeUntilNextBehaviorThink = 0.f;
	}
}

void AProtoNonPlayerController::StopBehaviorMovementForSeconds(float StopSeconds)
{
	UWorld* World = GetWorld();
	if (!IsValid(World) || StopSeconds <= 0.f)
	{
		return;
	}

	MovementStoppedUntilTime = FMath::Max(MovementStoppedUntilTime, World->GetTimeSeconds() + StopSeconds);
	StopMovement();
	ClearCachedMoveCommand();
	UE_LOG(LogTemp, Log, TEXT("NonPlayer movement stopped: %s Seconds=%.2f."),
		*GetNameSafe(GetPawn()),
		StopSeconds);
}

void AProtoNonPlayerController::HandleBehaviorBrainTimer()
{
	UpdateBehaviorBrain(FMath::Max(0.05f, FMath::Min(BehaviorThinkInterval, 0.25f)));
}

void AProtoNonPlayerController::UpdateBehaviorBrain(float DeltaTime)
{
	if (!bEnableBehaviorBrain || bBehaviorBrainPaused)
	{
		return;
	}

	AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(ControlledCharacter) || ControlledCharacter->IsDead() || !IsValid(ControlledBehavior) || !IsValid(ControlledBehavior->GetBehaviorData()))
	{
		ClearBehaviorTargetAndMovement();
		return;
	}

	UpdateObservedPlayerDetectionStatus();

	if (!ControlledBehavior->IsAggressive() && !ControlledBehavior->CanWarn() && !ControlledBehavior->CanFlee() && !IsForcedFleeActive())
	{
		CurrentBehaviorTarget.Reset();
		SetBehaviorState(EProtoNonPlayerBehaviorState::Idle);
		ClearFocus(EAIFocusPriority::Gameplay);
		StopMovement();
		ClearCachedMoveCommand();
		return;
	}

	TimeUntilNextBehaviorThink -= DeltaTime;
	if (TimeUntilNextBehaviorThink > 0.f)
	{
		return;
	}

	TimeUntilNextBehaviorThink = BehaviorThinkInterval;

	AProtoCharacter* TargetCharacter = CurrentBehaviorTarget.Get();
	const bool bCanSenseCurrentTarget = CanSenseBehaviorTarget(TargetCharacter);
	if (TargetCharacter && TargetCharacter->IsA<AProtoPlayer>())
	{
		UpdatePlayerDetectionStatus(TargetCharacter, bCanSenseCurrentTarget);
	}

	if (bCanSenseCurrentTarget)
	{
		MarkTargetSeen(TargetCharacter);
	}
	else if (IsValidBehaviorTarget(TargetCharacter) && (HasRecentSightMemory() || SearchStartTime >= 0.f))
	{
		SetBehaviorState(EProtoNonPlayerBehaviorState::Searching);
		if (IsBehaviorMovementStopped())
		{
			StopMovement();
			ClearCachedMoveCommand();
			return;
		}
		if (!SearchLastKnownTargetLocation())
		{
			StopMovement();
		}
		return;
	}
	else
	{
		TargetCharacter = FindBestBehaviorTarget();
		CurrentBehaviorTarget = TargetCharacter;
		if (IsValid(TargetCharacter))
		{
			if (TargetCharacter->IsA<AProtoPlayer>())
			{
				UpdatePlayerDetectionStatus(TargetCharacter, true);
			}
			MarkTargetSeen(TargetCharacter);
		}
	}

	if (!IsValid(TargetCharacter))
	{
		ClearBehaviorTargetAndMovement();
		return;
	}

	HandleBehaviorTarget(TargetCharacter);
}

AProtoCharacter* AProtoNonPlayerController::FindBestBehaviorTarget() const
{
	UWorld* World = GetWorld();
	const AActor* ControlledActor = GetPawn();
	if (!IsValid(World) || !IsValid(ControlledActor))
	{
		return nullptr;
	}

	UProtoWorldRegistrySubsystem* RegistrySubsystem = World->GetSubsystem<UProtoWorldRegistrySubsystem>();
	if (!IsValid(RegistrySubsystem))
	{
		return nullptr;
	}

	AProtoCharacter* BestTarget = nullptr;
	float BestDistanceSquared = TNumericLimits<float>::Max();

	for (AProtoCharacter* CandidateCharacter : RegistrySubsystem->GetRegisteredCharacters())
	{
		if (!CanSenseBehaviorTarget(CandidateCharacter))
		{
			continue;
		}

		if (!ShouldAttackActor(CandidateCharacter) && !ShouldWarnActor(CandidateCharacter) && !ShouldFleeFromActor(CandidateCharacter))
		{
			continue;
		}

		const float CandidateDistanceSquared = FVector::DistSquared(ControlledActor->GetActorLocation(), CandidateCharacter->GetActorLocation());
		if (CandidateDistanceSquared < BestDistanceSquared)
		{
			BestDistanceSquared = CandidateDistanceSquared;
			BestTarget = CandidateCharacter;
		}
	}

	return BestTarget;
}

void AProtoNonPlayerController::HandleBehaviorTarget(AProtoCharacter* TargetCharacter)
{
	if (!IsValidBehaviorTarget(TargetCharacter))
	{
		CurrentBehaviorTarget.Reset();
		SetBehaviorState(EProtoNonPlayerBehaviorState::Idle);
		ClearFocus(EAIFocusPriority::Gameplay);
		StopMovement();
		ClearCachedMoveCommand();
		return;
	}

	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	if (!IsValid(ControlledBehavior) || !IsValid(ControlledCharacter))
	{
		return;
	}

	SetFocus(TargetCharacter, EAIFocusPriority::Gameplay);

	if (IsBehaviorMovementStopped())
	{
		StopMovement();
		ClearCachedMoveCommand();
		if (ShouldAttackActor(TargetCharacter) && IsTargetInAttackRange(TargetCharacter))
		{
			if (TryAttackTarget(TargetCharacter))
			{
				SetBehaviorState(EProtoNonPlayerBehaviorState::Attacking);
				return;
			}
		}

		SetBehaviorState(EProtoNonPlayerBehaviorState::HoldingDistance);
		return;
	}

	if (IsForcedFleeActive())
	{
		SetBehaviorState(EProtoNonPlayerBehaviorState::Fleeing);
		MoveAwayFromActor(TargetCharacter);
		return;
	}

	if (ShouldFleeFromActor(TargetCharacter))
	{
		SetBehaviorState(EProtoNonPlayerBehaviorState::Fleeing);
		MoveAwayFromActor(TargetCharacter);
		return;
	}

	if (ShouldAttackActor(TargetCharacter))
	{
		AlertNearbyAllies(TargetCharacter);

		const UProtoEquipmentComponent* EquipmentComponent = ControlledCharacter->GetEquipmentComponent();
		const UProtoWeaponData* WeaponData = IsValid(EquipmentComponent) ? EquipmentComponent->GetEquippedWeaponData() : nullptr;

		const bool bRangedWeapon = IsRangedWeapon(WeaponData);
		if (bRangedWeapon && ShouldBackpedalFromTarget(TargetCharacter, WeaponData))
		{
			SetBehaviorState(EProtoNonPlayerBehaviorState::HoldingDistance);
			if (MoveToRangedCombatSpacing(TargetCharacter))
			{
				return;
			}
		}

		if (ShouldApproachTarget(TargetCharacter, WeaponData))
		{
			SetBehaviorState(EProtoNonPlayerBehaviorState::Approaching);
			MoveToCombatDistance(TargetCharacter, WeaponData);
			return;
		}

		StopMovement();
		ClearCachedMoveCommand();
		if (TryAttackTarget(TargetCharacter))
		{
			SetBehaviorState(EProtoNonPlayerBehaviorState::Attacking);
			return;
		}

		SetBehaviorState(EProtoNonPlayerBehaviorState::HoldingDistance);
		return;
	}

	if (ShouldWarnActor(TargetCharacter))
	{
		HandleWarningTarget(TargetCharacter);
		return;
	}

	CurrentBehaviorTarget.Reset();
	SetBehaviorState(EProtoNonPlayerBehaviorState::Idle);
	ClearFocus(EAIFocusPriority::Gameplay);
	StopMovement();
	ClearCachedMoveCommand();
}

bool AProtoNonPlayerController::IsForcedFleeActive() const
{
	return GetWorld() && GetWorld()->GetTimeSeconds() < ForcedFleeEndTime;
}

bool AProtoNonPlayerController::IsBehaviorMovementStopped() const
{
	return GetWorld() && GetWorld()->GetTimeSeconds() < MovementStoppedUntilTime;
}

void AProtoNonPlayerController::SetBehaviorState(EProtoNonPlayerBehaviorState NewBehaviorState)
{
	if (BehaviorState == NewBehaviorState)
	{
		return;
	}

	BehaviorState = NewBehaviorState;

	UE_LOG(LogTemp, Log, TEXT("NonPlayer behavior state changed: %s -> %d Target=%s."),
		*GetNameSafe(GetPawn()),
		static_cast<int32>(BehaviorState),
		*GetNameSafe(CurrentBehaviorTarget.Get()));
}

void AProtoNonPlayerController::MarkTargetSeen(AProtoCharacter* TargetCharacter)
{
	if (!IsValid(TargetCharacter) || !GetWorld())
	{
		return;
	}

	LastSeenTargetTime = GetWorld()->GetTimeSeconds();
	LastKnownTargetLocation = TargetCharacter->GetActorLocation();
	SearchStartTime = -1000.f;
}

void AProtoNonPlayerController::AlertNearbyAllies(AProtoCharacter* ThreatCharacter)
{
	if (bPropagatingAllyAlert || !IsValid(ThreatCharacter))
	{
		return;
	}

	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	UWorld* World = GetWorld();
	if (!IsValid(ControlledCharacter) || !IsValid(ControlledBehavior) || !ControlledBehavior->CanAlertAllies() || !IsValid(World))
	{
		return;
	}

	const float CurrentTime = World->GetTimeSeconds();
	if (AllyAlertRepeatInterval > 0.f && CurrentTime - LastAllyAlertTime < AllyAlertRepeatInterval)
	{
		return;
	}

	LastAllyAlertTime = CurrentTime;

	TGuardValue<bool> GuardAlert(bPropagatingAllyAlert, true);

	UProtoWorldRegistrySubsystem* RegistrySubsystem = World->GetSubsystem<UProtoWorldRegistrySubsystem>();
	if (!IsValid(RegistrySubsystem))
	{
		return;
	}

	for (AProtoCharacter* AllyCharacter : RegistrySubsystem->GetRegisteredCharacters())
	{
		if (!IsValid(AllyCharacter) || AllyCharacter == ControlledCharacter || AllyCharacter == ThreatCharacter || AllyCharacter->IsDead())
		{
			continue;
		}

		if (FVector::DistSquared(ControlledCharacter->GetActorLocation(), AllyCharacter->GetActorLocation())
			> FMath::Square(ControlledBehavior->GetAllyAlertRadius()))
		{
			continue;
		}

		AProtoNonPlayerController* AllyController = Cast<AProtoNonPlayerController>(AllyCharacter->GetController());
		if (!IsValid(AllyController) || !AllyController->ShouldAssistAgainstActor(const_cast<AProtoCharacter*>(ControlledCharacter), ThreatCharacter))
		{
			continue;
		}

		if (ControlledBehavior->RequiresLineOfSightToDetect() && !CanSeeBehaviorTarget(AllyCharacter))
		{
			continue;
		}

		AllyController->NotifyAllyTarget(const_cast<AProtoCharacter*>(ControlledCharacter), ThreatCharacter);
	}
}

void AProtoNonPlayerController::ClearBehaviorTargetAndMovement()
{
	if (AProtoCharacter* TargetCharacter = CurrentBehaviorTarget.Get(); IsValid(TargetCharacter) && TargetCharacter->IsA<AProtoPlayer>())
	{
		UpdatePlayerDetectionStatus(TargetCharacter, false);
	}
	CurrentBehaviorTarget.Reset();
	LastKnownTargetLocation = FVector::ZeroVector;
	LastSeenTargetTime = -1000.f;
	SearchStartTime = -1000.f;
	SetBehaviorState(EProtoNonPlayerBehaviorState::Idle);
	ClearFocus(EAIFocusPriority::Gameplay);
	StopMovement();
	ClearCachedMoveCommand();
}

bool AProtoNonPlayerController::HasRecentSightMemory() const
{
	const UWorld* World = GetWorld();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(World) || !IsValid(ControlledBehavior) || LastSeenTargetTime < 0.f)
	{
		return false;
	}

	return World->GetTimeSeconds() - LastSeenTargetTime <= ControlledBehavior->GetLoseSightMemoryTime();
}

bool AProtoNonPlayerController::SearchLastKnownTargetLocation()
{
	UWorld* World = GetWorld();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(World) || !IsValid(ControlledBehavior))
	{
		return false;
	}

	const float CurrentTime = World->GetTimeSeconds();
	if (SearchStartTime < 0.f)
	{
		SearchStartTime = CurrentTime;
	}

	if (ControlledBehavior->GetSearchDuration() > 0.f && CurrentTime - SearchStartTime > ControlledBehavior->GetSearchDuration())
	{
		CurrentBehaviorTarget.Reset();
		SetBehaviorState(EProtoNonPlayerBehaviorState::Idle);
		ClearFocus(EAIFocusPriority::Gameplay);
		StopMovement();
		ClearCachedMoveCommand();
		return false;
	}

	RequestMoveToLocation(LastKnownTargetLocation, HoldDistanceTolerance);
	return true;
}

void AProtoNonPlayerController::MoveAwayFromActor(AActor* ThreatActor)
{
	APawn* ControlledPawn = GetPawn();
	if (!IsValid(ControlledPawn) || !IsValid(ThreatActor))
	{
		return;
	}

	const FVector FromThreat = ControlledPawn->GetActorLocation() - ThreatActor->GetActorLocation();
	const FVector FleeDirection = FromThreat.IsNearlyZero() ? ControlledPawn->GetActorForwardVector() : FromThreat.GetSafeNormal();
	const FVector DesiredLocation = ControlledPawn->GetActorLocation() + FleeDirection * FleeDistance;

	if (UNavigationSystemV1* NavSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
	{
		FNavLocation ProjectedLocation;
		if (NavSystem->ProjectPointToNavigation(DesiredLocation, ProjectedLocation, FVector(300.f, 300.f, 300.f)))
		{
			RequestMoveToLocation(ProjectedLocation.Location, FleeAcceptanceRadius);
			return;
		}
	}

	RequestMoveToLocation(DesiredLocation, FleeAcceptanceRadius);
}

bool AProtoNonPlayerController::MoveToCombatDistance(AProtoCharacter* TargetCharacter, const UProtoWeaponData* WeaponData)
{
	APawn* ControlledPawn = GetPawn();
	UWorld* World = GetWorld();
	if (!IsValid(ControlledPawn) || !IsValid(TargetCharacter) || !IsValid(World))
	{
		return false;
	}

	if (!IsRangedWeapon(WeaponData))
	{
		const float MeleeAcceptanceRadius = FMath::Max(50.f, GetAttackRangeForTarget(TargetCharacter) * 0.8f);
		return RequestMoveToActor(TargetCharacter, MeleeAcceptanceRadius);
	}

	const float DesiredDistance = GetDesiredCombatDistance(TargetCharacter, WeaponData);
	const FVector FromTarget = ControlledPawn->GetActorLocation() - TargetCharacter->GetActorLocation();
	const FVector DirectionFromTarget = FromTarget.IsNearlyZero()
		? -TargetCharacter->GetActorForwardVector()
		: FromTarget.GetSafeNormal();
	const FVector DesiredLocation = TargetCharacter->GetActorLocation() + DirectionFromTarget * DesiredDistance;
	const float AcceptanceRadius = FMath::Max(25.f, HoldDistanceTolerance);

	if (UNavigationSystemV1* NavSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(World))
	{
		FNavLocation ProjectedLocation;
		if (NavSystem->ProjectPointToNavigation(DesiredLocation, ProjectedLocation, FVector(300.f, 300.f, 300.f)))
		{
			return RequestMoveToLocation(ProjectedLocation.Location, AcceptanceRadius);
		}
	}

	return RequestMoveToLocation(DesiredLocation, AcceptanceRadius);
}

bool AProtoNonPlayerController::RequestMoveToActor(AActor* GoalActor, float AcceptanceRadius)
{
	if (!IsValid(GoalActor) || !ShouldIssueMoveCommandToActor(GoalActor))
	{
		return false;
	}

	if (bLogMovementRequests)
	{
		UE_LOG(LogTemp, Warning, TEXT("NonPlayer MoveToActor requested: Pawn=%s Goal=%s Acceptance=%.2f State=%d."),
			*GetNameSafe(GetPawn()),
			*GetNameSafe(GoalActor),
			AcceptanceRadius,
			static_cast<int32>(BehaviorState));
	}

	const EPathFollowingRequestResult::Type MoveResult = MoveToActor(
		GoalActor,
		AcceptanceRadius,
		true,
		true,
		true,
		nullptr,
		true);

	if (MoveResult == EPathFollowingRequestResult::Failed)
	{
		return false;
	}

	LastMoveCommandTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	LastMoveGoalActor = GoalActor;
	LastMoveGoalLocation = GoalActor->GetActorLocation();
	bLastMoveCommandWasActor = true;
	return true;
}

bool AProtoNonPlayerController::RequestMoveToLocation(const FVector& GoalLocation, float AcceptanceRadius, bool bForce)
{
	if (!ShouldIssueMoveCommandToLocation(GoalLocation, bForce))
	{
		return false;
	}

	if (bLogMovementRequests)
	{
		UE_LOG(LogTemp, Warning, TEXT("NonPlayer MoveToLocation requested: Pawn=%s Goal=%s Acceptance=%.2f Force=%s State=%d Target=%s."),
			*GetNameSafe(GetPawn()),
			*GoalLocation.ToString(),
			AcceptanceRadius,
			bForce ? TEXT("true") : TEXT("false"),
			static_cast<int32>(BehaviorState),
			*GetNameSafe(CurrentBehaviorTarget.Get()));
	}

	const EPathFollowingRequestResult::Type MoveResult = MoveToLocation(GoalLocation, AcceptanceRadius, true, true, true, true);
	if (MoveResult == EPathFollowingRequestResult::Failed)
	{
		return false;
	}

	LastMoveCommandTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	LastMoveGoalActor.Reset();
	LastMoveGoalLocation = GoalLocation;
	bLastMoveCommandWasActor = false;
	return true;
}

bool AProtoNonPlayerController::ShouldIssueMoveCommandToActor(AActor* GoalActor) const
{
	const UWorld* World = GetWorld();
	if (!IsValid(World) || !IsValid(GoalActor))
	{
		return false;
	}

	const float CurrentTime = World->GetTimeSeconds();
	if (MoveCommandMinInterval > 0.f && CurrentTime - LastMoveCommandTime < MoveCommandMinInterval)
	{
		if (bLastMoveCommandWasActor && LastMoveGoalActor.Get() == GoalActor)
		{
			return false;
		}
	}

	return true;
}

bool AProtoNonPlayerController::ShouldIssueMoveCommandToLocation(const FVector& GoalLocation, bool bForce) const
{
	if (bForce)
	{
		return true;
	}

	const UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return false;
	}

	const float CurrentTime = World->GetTimeSeconds();
	if (MoveCommandMinInterval > 0.f && CurrentTime - LastMoveCommandTime < MoveCommandMinInterval)
	{
		if (!bLastMoveCommandWasActor && FVector::DistSquared(LastMoveGoalLocation, GoalLocation) <= FMath::Square(MoveDestinationUpdateTolerance))
		{
			return false;
		}
	}

	if (!bLastMoveCommandWasActor && FVector::DistSquared(LastMoveGoalLocation, GoalLocation) <= FMath::Square(MoveDestinationUpdateTolerance))
	{
		return false;
	}

	return true;
}

void AProtoNonPlayerController::ClearCachedMoveCommand()
{
	LastMoveGoalActor.Reset();
	LastMoveGoalLocation = FVector::ZeroVector;
	bLastMoveCommandWasActor = false;
	LastMoveCommandTime = -1000.f;
}

void AProtoNonPlayerController::HandleWarningTarget(AProtoCharacter* TargetCharacter)
{
	SetBehaviorState(EProtoNonPlayerBehaviorState::Warning);
	StopMovement();
	ClearCachedMoveCommand();

	UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return;
	}

	const float CurrentTime = World->GetTimeSeconds();
	if (WarningRepeatInterval > 0.f && CurrentTime - LastWarningTime < WarningRepeatInterval)
	{
		return;
	}

	LastWarningTime = CurrentTime;
	UE_LOG(LogTemp, Log, TEXT("NonPlayer %s warning %s."), *GetNameSafe(GetPawn()), *GetNameSafe(TargetCharacter));
}

bool AProtoNonPlayerController::MoveToRangedCombatSpacing(AProtoCharacter* TargetCharacter)
{
	APawn* ControlledPawn = GetPawn();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	UWorld* World = GetWorld();
	if (!IsValid(ControlledPawn) || !IsValid(TargetCharacter) || !IsValid(ControlledBehavior) || !IsValid(World))
	{
		return false;
	}

	const float CurrentTime = World->GetTimeSeconds();
	if (ControlledBehavior->GetCombatRepositionInterval() > 0.f
		&& CurrentTime - LastCombatRepositionTime < ControlledBehavior->GetCombatRepositionInterval())
	{
		return true;
	}

	const FVector FromTarget = ControlledPawn->GetActorLocation() - TargetCharacter->GetActorLocation();
	const FVector RepositionDirection = FromTarget.IsNearlyZero() ? -ControlledPawn->GetActorForwardVector() : FromTarget.GetSafeNormal();
	const float BackpedalDistance = FMath::Max(ControlledBehavior->GetRangedBackpedalDistance(), ControlledBehavior->GetMinimumCombatDistance());
	const FVector DesiredLocation = ControlledPawn->GetActorLocation() + RepositionDirection * BackpedalDistance;
	const float AcceptanceRadius = ControlledBehavior->GetRangedRepositionAcceptanceRadius();

	if (UNavigationSystemV1* NavSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(World))
	{
		FNavLocation ProjectedLocation;
		if (NavSystem->ProjectPointToNavigation(DesiredLocation, ProjectedLocation, FVector(300.f, 300.f, 300.f)))
		{
			const bool bMoveRequested = RequestMoveToLocation(ProjectedLocation.Location, AcceptanceRadius);
			if (bMoveRequested)
			{
				LastCombatRepositionTime = CurrentTime;
			}
			return bMoveRequested;
		}
	}

	const bool bMoveRequested = RequestMoveToLocation(DesiredLocation, AcceptanceRadius);
	if (bMoveRequested)
	{
		LastCombatRepositionTime = CurrentTime;
	}
	return bMoveRequested;
}

bool AProtoNonPlayerController::IsCurrentTargetRecentDamagedThreat(AActor* CandidateActor) const
{
	if (!IsValid(CandidateActor) || CurrentBehaviorTarget.Get() != CandidateActor || !GetWorld())
	{
		return false;
	}

	return GetWorld()->GetTimeSeconds() - LastDamagedThreatTime <= DamagedThreatMemoryTime;
}

float AProtoNonPlayerController::GetEffectiveDetectionRadiusForActor(AActor* CandidateActor) const
{
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(ControlledBehavior))
	{
		return 0.f;
	}

	const float BaseDetectionRadius = FMath::Max(0.f, ControlledBehavior->GetDetectionRadius());
	const AProtoPlayer* CandidatePlayer = Cast<AProtoPlayer>(CandidateActor);
	if (!IsValid(CandidatePlayer) || !CandidatePlayer->IsStealthed())
	{
		return BaseDetectionRadius;
	}

	const int32 StealthTalentValue = GetCandidateStealthTalentValue(CandidateActor);
	const float TalentMultiplier = FMath::Clamp(
		1.f - static_cast<float>(StealthTalentValue) * ControlledBehavior->GetStealthTalentDetectionRadiusReductionPerPoint(),
		0.f,
		1.f);
	const float StealthedDetectionRadius = BaseDetectionRadius
		* ControlledBehavior->GetStealthedDetectionRadiusMultiplier()
		* TalentMultiplier;

	return FMath::Max(ControlledBehavior->GetMinimumStealthedDetectionRadius(), StealthedDetectionRadius);
}

int32 AProtoNonPlayerController::GetCandidateStealthTalentValue(AActor* CandidateActor) const
{
	const AProtoPlayer* CandidatePlayer = Cast<AProtoPlayer>(CandidateActor);
	if (!IsValid(CandidatePlayer))
	{
		return 0;
	}

	const AProtoPlayerState* ProtoPlayerState = CandidatePlayer->GetPlayerState<AProtoPlayerState>();
	const UProtoTalentComponent* TalentComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetTalentComponent() : nullptr;
	return IsValid(TalentComponent) ? TalentComponent->GetTalentValueById(Talent_Stealth) : 0;
}

bool AProtoNonPlayerController::IsStealthedActorInsideDetectionCone(AActor* CandidateActor) const
{
	const AActor* ControlledActor = GetPawn();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	const AProtoPlayer* CandidatePlayer = Cast<AProtoPlayer>(CandidateActor);
	if (!IsValid(ControlledActor) || !IsValid(CandidatePlayer) || !CandidatePlayer->IsStealthed() || !IsValid(ControlledBehavior))
	{
		return true;
	}

	const float HalfAngleDegrees = ControlledBehavior->GetStealthedDetectionHalfAngleDegrees();
	if (HalfAngleDegrees >= 180.f)
	{
		return true;
	}

	FVector DirectionToCandidate = CandidatePlayer->GetActorLocation() - ControlledActor->GetActorLocation();
	DirectionToCandidate.Z = 0.f;
	if (DirectionToCandidate.IsNearlyZero())
	{
		return true;
	}

	const FVector Forward = ControlledActor->GetActorForwardVector().GetSafeNormal2D();
	const float Dot = FVector::DotProduct(Forward, DirectionToCandidate.GetSafeNormal());
	const float RequiredDot = FMath::Cos(FMath::DegreesToRadians(HalfAngleDegrees));
	return Dot >= RequiredDot;
}

void AProtoNonPlayerController::UpdatePlayerDetectionStatus(AProtoCharacter* TargetCharacter, bool bCanSenseTarget)
{
	const AActor* ControlledActor = GetPawn();
	AProtoPlayer* PlayerTarget = Cast<AProtoPlayer>(TargetCharacter);
	AProtoPlayerController* PlayerController = IsValid(PlayerTarget)
		? Cast<AProtoPlayerController>(PlayerTarget->GetController())
		: Cast<AProtoPlayerController>(UGameplayStatics::GetPlayerController(this, 0));

	if (!IsValid(ControlledActor) || !IsValid(PlayerController))
	{
		return;
	}

	if (!IsValid(PlayerTarget) || !bCanSenseTarget)
	{
		PlayerController->ClearWorldStatus(const_cast<AActor*>(ControlledActor));
		return;
	}

	const bool bCombatThreat = ShouldAttackActor(PlayerTarget) || IsCurrentTargetRecentDamagedThreat(PlayerTarget);
	const float DetectionStatusLifetime = FMath::Max(0.5f, BehaviorThinkInterval + 0.25f);

	FProtoWorldStatusTextStyle DetectionTextStyle;
	DetectionTextStyle.bOverrideTextColor = true;
	PlayerController->SetWorldStatusWithStyle(
		const_cast<AActor*>(ControlledActor),
		bCombatThreat
			? NSLOCTEXT("ProtoNonPlayerController", "CombatWorldStatus", "COMBAT")
			: NSLOCTEXT("ProtoNonPlayerController", "VisibleWorldStatus", "VISIBLE"),
		bCombatThreat ? EProtoWorldStatusType::Combat : EProtoWorldStatusType::Visible,
		bCombatThreat ? FLinearColor(1.f, 0.f, 0.f, 1.f) : FLinearColor(1.f, 1.f, 0.f, 1.f),
		bCombatThreat ? 100 : 20,
		DetectionTextStyle,
		DetectionStatusLifetime);
}

void AProtoNonPlayerController::UpdateObservedPlayerDetectionStatus()
{
	AProtoPlayer* PlayerTarget = Cast<AProtoPlayer>(UGameplayStatics::GetPlayerPawn(this, 0));
	AProtoPlayerController* PlayerController = IsValid(PlayerTarget)
		? Cast<AProtoPlayerController>(PlayerTarget->GetController())
		: nullptr;
	AActor* ControlledActor = GetPawn();
	if (!IsValid(PlayerTarget) || !IsValid(PlayerController) || !IsValid(ControlledActor))
	{
		return;
	}

	if (!PlayerTarget->IsStealthed())
	{
		PlayerController->ClearWorldStatus(ControlledActor);
		return;
	}

	UpdatePlayerDetectionStatus(PlayerTarget, CanSenseBehaviorTarget(PlayerTarget));
}

float AProtoNonPlayerController::GetAttackRangeForTarget(AProtoCharacter* TargetCharacter) const
{
	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	if (!IsValid(ControlledCharacter) || !IsValid(TargetCharacter))
	{
		return 0.f;
	}

	const UProtoEquipmentComponent* EquipmentComponent = ControlledCharacter->GetEquipmentComponent();
	const UProtoWeaponData* WeaponData = IsValid(EquipmentComponent) ? EquipmentComponent->GetEquippedWeaponData() : nullptr;
	if (IsValid(WeaponData))
	{
		return WeaponData->EffectiveRange > 0.f ? WeaponData->EffectiveRange : UnarmedAttackRange;
	}

	return UnarmedAttackRange;
}

float AProtoNonPlayerController::GetDesiredCombatDistance(AProtoCharacter* TargetCharacter, const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(TargetCharacter))
	{
		return 0.f;
	}

	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	const float AttackRange = GetAttackRangeForTarget(TargetCharacter);
	if (!IsValid(ControlledBehavior))
	{
		return FMath::Max(0.f, AttackRange - HoldDistanceTolerance);
	}

	if (!IsRangedWeapon(WeaponData))
	{
		return FMath::Max(25.f, AttackRange * 0.65f);
	}

	const float MaximumCombatDistance = ControlledBehavior->GetMaximumCombatDistance() > 0.f
		? ControlledBehavior->GetMaximumCombatDistance()
		: AttackRange;
	const float UpperDistance = FMath::Max(50.f, FMath::Min(AttackRange, MaximumCombatDistance));
	const float LowerDistance = FMath::Clamp(
		ControlledBehavior->GetMinimumCombatDistance() + HoldDistanceTolerance,
		50.f,
		UpperDistance);

	return FMath::Clamp(ControlledBehavior->GetPreferredCombatDistance(), LowerDistance, UpperDistance);
}

bool AProtoNonPlayerController::ShouldBackpedalFromTarget(AProtoCharacter* TargetCharacter, const UProtoWeaponData* WeaponData) const
{
	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(ControlledCharacter) || !IsValid(TargetCharacter) || !IsValid(ControlledBehavior) || !IsRangedWeapon(WeaponData))
	{
		return false;
	}

	const float Distance = FVector::Dist(ControlledCharacter->GetActorLocation(), TargetCharacter->GetActorLocation());
	const float BackpedalDistance = FMath::Max(0.f, ControlledBehavior->GetMinimumCombatDistance() - HoldDistanceTolerance);
	return Distance < BackpedalDistance;
}

bool AProtoNonPlayerController::ShouldApproachTarget(AProtoCharacter* TargetCharacter, const UProtoWeaponData* WeaponData) const
{
	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	if (!IsValid(ControlledCharacter) || !IsValid(TargetCharacter))
	{
		return false;
	}

	const float Distance = FVector::Dist(ControlledCharacter->GetActorLocation(), TargetCharacter->GetActorLocation());
	if (!IsRangedWeapon(WeaponData))
	{
		return Distance > GetAttackRangeForTarget(TargetCharacter) + CombatAttackRangeTolerance * 2.f;
	}

	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	const float AttackRange = GetAttackRangeForTarget(TargetCharacter);
	const float MaximumCombatDistance = IsValid(ControlledBehavior) && ControlledBehavior->GetMaximumCombatDistance() > 0.f
		? ControlledBehavior->GetMaximumCombatDistance()
		: AttackRange;
	const float AllowedAttackDistance = FMath::Max(0.f, FMath::Min(AttackRange, MaximumCombatDistance));
	if (Distance > AllowedAttackDistance)
	{
		return true;
	}

	const float DesiredCombatDistance = GetDesiredCombatDistance(TargetCharacter, WeaponData);
	return Distance > DesiredCombatDistance + HoldDistanceTolerance + MoveDestinationUpdateTolerance;
}

bool AProtoNonPlayerController::IsTargetInAttackRange(AProtoCharacter* TargetCharacter) const
{
	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	if (!IsValid(ControlledCharacter) || !IsValid(TargetCharacter))
	{
		return false;
	}

	const float Distance = FVector::Dist(ControlledCharacter->GetActorLocation(), TargetCharacter->GetActorLocation());
	return Distance <= GetAttackRangeForTarget(TargetCharacter) + CombatAttackRangeTolerance;
}

void AProtoNonPlayerController::FaceBehaviorTarget(AProtoCharacter* TargetCharacter) const
{
	APawn* ControlledPawn = GetPawn();
	if (!IsValid(ControlledPawn) || !IsValid(TargetCharacter) || !GetWorld())
	{
		return;
	}

	FVector ToTarget = TargetCharacter->GetActorLocation() - ControlledPawn->GetActorLocation();
	ToTarget.Z = 0.f;
	if (ToTarget.IsNearlyZero())
	{
		return;
	}

	const float CurrentYaw = ControlledPawn->GetActorRotation().Yaw;
	const float TargetYaw = ToTarget.Rotation().Yaw;
	const float NewYaw = FMath::FixedTurn(CurrentYaw, TargetYaw, FMath::Max(0.f, CombatFacingRotationSpeed) * GetWorld()->GetDeltaSeconds());
	ControlledPawn->SetActorRotation(FRotator(0.f, NewYaw, 0.f));
}

float AProtoNonPlayerController::GetAttackRateMultiplier() const
{
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	const AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	const UProtoEquipmentComponent* EquipmentComponent = IsValid(ControlledCharacter) ? ControlledCharacter->GetEquipmentComponent() : nullptr;
	const UProtoWeaponData* WeaponData = IsValid(EquipmentComponent) ? EquipmentComponent->GetEquippedWeaponData() : nullptr;
	const float BehaviorAttackRateMultiplier = IsValid(ControlledBehavior) ? ControlledBehavior->GetAttackRateMultiplier() : 0.65f;
	const float BodyAttackRateMultiplier = IsValid(ControlledCharacter) && IsValid(WeaponData)
		? ControlledCharacter->GetBodyPartAttackRateMultiplier(WeaponData->WeaponItemType)
		: 1.f;
	return FMath::Max(0.01f, BehaviorAttackRateMultiplier * BodyAttackRateMultiplier);
}

bool AProtoNonPlayerController::IsRangedWeapon(const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(WeaponData))
	{
		return false;
	}

	return WeaponData->WeaponItemType == EProtoWeaponItemType::Pistol
		|| WeaponData->WeaponItemType == EProtoWeaponItemType::Rifle
		|| WeaponData->WeaponItemType == EProtoWeaponItemType::Shotgun
		|| WeaponData->WeaponItemType == EProtoWeaponItemType::Explosive;
}

UAnimMontage* AProtoNonPlayerController::GetAttackMontage(const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(WeaponData))
	{
		return nullptr;
	}

	if (IsValid(WeaponData->AttackMontage) && IsValid(WeaponData->AlternateAttackMontage))
	{
		return NextDefaultAttackMontageIndex % 2 == 0
			? WeaponData->AttackMontage
			: WeaponData->AlternateAttackMontage;
	}

	return IsValid(WeaponData->AttackMontage)
		? WeaponData->AttackMontage
		: WeaponData->AlternateAttackMontage;
}

float AProtoNonPlayerController::GetAttackMontagePlayRate(const UProtoWeaponData* WeaponData, const UAnimMontage* AttackMontage) const
{
	if (!IsValid(WeaponData))
	{
		return 1.f;
	}

	float PlayRate = FMath::Max(0.01f, WeaponData->AttackMontagePlayRateMultiplier) * GetAttackRateMultiplier();
	if (IsValid(AttackMontage))
	{
		const float SecondsPerAttack = WeaponData->GetSecondsPerAttack();
		if (SecondsPerAttack > 0.f)
		{
			PlayRate *= AttackMontage->GetPlayLength() / SecondsPerAttack;
		}
	}

	return FMath::Max(0.01f, PlayRate);
}

bool AProtoNonPlayerController::PlayAttackMontage(const UProtoWeaponData* WeaponData)
{
	AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	if (!IsValid(ControlledCharacter) || !IsValid(WeaponData) || !IsValid(ControlledCharacter->GetMesh()))
	{
		return false;
	}

	UAnimMontage* AttackMontage = GetAttackMontage(WeaponData);
	const bool bUsingDefaultAlternatingMontage = IsValid(WeaponData->AttackMontage)
		&& IsValid(WeaponData->AlternateAttackMontage)
		&& AttackMontage != WeaponData->AimedAttackMontage
		&& AttackMontage != WeaponData->PowerAttackMontage;
	if (!IsValid(AttackMontage))
	{
		return false;
	}

	UAnimInstance* AnimInstance = ControlledCharacter->GetMesh()->GetAnimInstance();
	if (!IsValid(AnimInstance))
	{
		return false;
	}

	const float PlayRate = GetAttackMontagePlayRate(WeaponData, AttackMontage);
	const float Duration = AnimInstance->Montage_Play(AttackMontage, PlayRate);
	if (Duration <= 0.f)
	{
		return false;
	}

	if (bUsingDefaultAlternatingMontage)
	{
		++NextDefaultAttackMontageIndex;
	}

	UE_LOG(LogTemp, Log, TEXT("NonPlayer attack montage play requested: Character=%s Weapon=%s Montage=%s PlayRate=%.2f Duration=%.3f."),
		*GetNameSafe(ControlledCharacter),
		*GetNameSafe(WeaponData),
		*GetNameSafe(AttackMontage),
		PlayRate,
		Duration);

	return true;
}

bool AProtoNonPlayerController::ApplyWeaponDamageToTarget(AProtoCharacter* TargetCharacter, const UProtoWeaponData* WeaponData, float DamageMultiplier, float& OutFinalDamage) const
{
	OutFinalDamage = 0.f;

	AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	if (!IsValid(ControlledCharacter) || !IsValid(TargetCharacter) || !IsValid(WeaponData) || TargetCharacter->IsDead())
	{
		return false;
	}

	FProtoDamageModifiers DamageModifiers;
	DamageModifiers.DamageMultiplier = FMath::Max(0.f, DamageMultiplier);
	if (const UProtoEquipmentComponent* EquipmentComponent = ControlledCharacter->GetEquipmentComponent())
	{
		DamageModifiers.ConditionPenalty = EquipmentComponent->GetEquippedWeaponConditionPerformanceMultiplier();
	}

	FProtoDamageResult DamageResult;
	const bool bAppliedDamage = UProtoDamageFunctionLibrary::ApplyWeaponDamage(
		ControlledCharacter,
		TargetCharacter,
		WeaponData,
		DamageModifiers,
		DamageResult);

	OutFinalDamage = DamageResult.FinalDamage;
	return bAppliedDamage;
}

bool AProtoNonPlayerController::ApplyRangedAttackToCurrentTarget(float DamageMultiplier)
{
	AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	AProtoCharacter* TargetCharacter = CurrentBehaviorTarget.Get();
	if (!IsValid(ControlledCharacter) || !IsValidBehaviorTarget(TargetCharacter))
	{
		return false;
	}

	const UProtoEquipmentComponent* EquipmentComponent = ControlledCharacter->GetEquipmentComponent();
	const UProtoWeaponData* WeaponData = IsValid(EquipmentComponent) ? EquipmentComponent->GetEquippedWeaponData() : nullptr;
	if (!IsValid(WeaponData) || !IsRangedWeapon(WeaponData))
	{
		return false;
	}

	FaceBehaviorTarget(TargetCharacter);

	const UProtoBehaviorComponent* BehaviorComponent = ControlledCharacter->GetBehaviorComponent();
	const float RangedAccuracy = IsValid(BehaviorComponent) ? BehaviorComponent->GetRangedAccuracy() : 0.55f;
	if (FMath::FRand() > RangedAccuracy)
	{
		UE_LOG(LogTemp, Log, TEXT("NonPlayer ranged attack missed: Character=%s Target=%s Weapon=%s Accuracy=%.2f."),
			*GetNameSafe(ControlledCharacter),
			*GetNameSafe(TargetCharacter),
			*GetNameSafe(WeaponData),
			RangedAccuracy);
		return false;
	}

	float FinalDamage = 0.f;
	const bool bAppliedDamage = ApplyWeaponDamageToTarget(TargetCharacter, WeaponData, DamageMultiplier, FinalDamage);
	if (bAppliedDamage)
	{
		UE_LOG(LogTemp, Log, TEXT("NonPlayer ranged attack notify hit: Character=%s Target=%s Weapon=%s Damage=%.2f."),
			*GetNameSafe(ControlledCharacter),
			*GetNameSafe(TargetCharacter),
			*GetNameSafe(WeaponData),
			FinalDamage);
	}

	return bAppliedDamage;
}

bool AProtoNonPlayerController::TryAttackTarget(AProtoCharacter* TargetCharacter)
{
	AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	if (!IsValid(ControlledCharacter) || !IsValidBehaviorTarget(TargetCharacter) || !GetWorld())
	{
		return false;
	}

	UProtoEquipmentComponent* EquipmentComponent = ControlledCharacter->GetEquipmentComponent();
	const UProtoWeaponData* WeaponData = IsValid(EquipmentComponent) ? EquipmentComponent->GetEquippedWeaponData() : nullptr;
	if (!IsValid(WeaponData))
	{
		UE_LOG(LogTemp, Warning, TEXT("NonPlayer %s cannot attack %s: no equipped or fallback weapon data."),
			*GetNameSafe(ControlledCharacter),
			*GetNameSafe(TargetCharacter));
		return false;
	}

	const float SecondsPerAttack = FMath::Max(0.05f, WeaponData->GetSecondsPerAttack() / GetAttackRateMultiplier());
	const float CurrentTime = GetWorld()->GetTimeSeconds();
	if (CurrentTime - LastAttackTime < SecondsPerAttack)
	{
		return false;
	}

	if (!EquipmentComponent->CanFireEquippedWeapon())
	{
		EquipmentComponent->ReloadEquippedWeaponFromInventory();
		if (!EquipmentComponent->CanFireEquippedWeapon())
		{
			return false;
		}
	}

	if (!IsTargetInAttackRange(TargetCharacter))
	{
		return false;
	}

	FaceBehaviorTarget(TargetCharacter);

	const bool bHasAttackMontage = IsValid(GetAttackMontage(WeaponData));

	if (!EquipmentComponent->ConsumeEquippedWeaponAmmo(1))
	{
		return false;
	}

	EquipmentComponent->DamageEquippedWeaponCondition(WeaponConditionLossPerAttack);
	LastAttackTime = CurrentTime;

	if (bHasAttackMontage && PlayAttackMontage(WeaponData))
	{
		UE_LOG(LogTemp, Log, TEXT("NonPlayer %s started attack on %s with %s. Damage waits for montage notify."),
			*GetNameSafe(ControlledCharacter),
			*GetNameSafe(TargetCharacter),
			*GetNameSafe(WeaponData));
		return true;
	}

	float FinalDamage = 0.f;
	const bool bAppliedDamage = ApplyWeaponDamageToTarget(TargetCharacter, WeaponData, 1.f, FinalDamage);
	UE_LOG(LogTemp, Warning, TEXT("NonPlayer %s used instant attack fallback on %s with %s. Damage=%.2f. Add attack montage notifies for animation-driven damage."),
		*GetNameSafe(ControlledCharacter),
		*GetNameSafe(TargetCharacter),
		*GetNameSafe(WeaponData),
		FinalDamage);

	return bAppliedDamage;
}
