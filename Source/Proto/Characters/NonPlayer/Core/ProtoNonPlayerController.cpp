// Sarillo Creative Co.


#include "ProtoNonPlayerController.h"

#include "Characters/Components/ProtoBehaviorComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Data/World/ProtoBehaviorData.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h"


// Sets default values
AProtoNonPlayerController::AProtoNonPlayerController()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AProtoNonPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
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

	const AProtoCharacter* CandidateCharacter = Cast<AProtoCharacter>(CandidateActor);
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
	if (IsCurrentTargetRecentDamagedThreat(CandidateActor))
	{
		return Confidence == EProtoConfidence::Cowardly
			|| Confidence == EProtoConfidence::Cautious
			|| (Confidence == EProtoConfidence::Average && !ControlledBehavior->IsAggressive());
	}

	return Confidence == EProtoConfidence::Cowardly
		|| Confidence == EProtoConfidence::Cautious
		|| (Confidence == EProtoConfidence::Average && ShouldAttackActor(CandidateActor))
		|| (Confidence == EProtoConfidence::Brave && IsActorTooCloseForCombat(CandidateActor));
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
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	return IsValid(ControlledActor)
		&& IsValid(CandidateActor)
		&& IsValid(ControlledBehavior)
		&& FVector::DistSquared(ControlledActor->GetActorLocation(), CandidateActor->GetActorLocation())
			<= FMath::Square(ControlledBehavior->GetDetectionRadius());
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

void AProtoNonPlayerController::NotifyDamagedByActor(AActor* DamageSourceActor)
{
	AProtoCharacter* DamageSourceCharacter = Cast<AProtoCharacter>(DamageSourceActor);
	if (!IsValidBehaviorTarget(DamageSourceCharacter))
	{
		return;
	}

	CurrentBehaviorTarget = DamageSourceCharacter;
	LastDamagedThreatTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	TimeUntilNextBehaviorThink = 0.f;

	HandleBehaviorTarget(DamageSourceCharacter);

	UE_LOG(LogTemp, Log, TEXT("NonPlayer %s notified of damage threat %s."),
		*GetNameSafe(GetPawn()),
		*GetNameSafe(DamageSourceCharacter));
}

// Called every frame
void AProtoNonPlayerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateBehaviorBrain(DeltaTime);
}

void AProtoNonPlayerController::UpdateBehaviorBrain(float DeltaTime)
{
	if (!bEnableBehaviorBrain)
	{
		return;
	}

	AProtoCharacter* ControlledCharacter = GetControlledProtoCharacter();
	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	if (!IsValid(ControlledCharacter) || ControlledCharacter->IsDead() || !IsValid(ControlledBehavior) || !IsValid(ControlledBehavior->GetBehaviorData()))
	{
		CurrentBehaviorTarget.Reset();
		SetBehaviorState(EProtoNonPlayerBehaviorState::Idle);
		StopMovement();
		return;
	}

	TimeUntilNextBehaviorThink -= DeltaTime;
	if (TimeUntilNextBehaviorThink > 0.f)
	{
		return;
	}

	TimeUntilNextBehaviorThink = BehaviorThinkInterval;

	AProtoCharacter* TargetCharacter = CurrentBehaviorTarget.Get();
	if (!IsValidBehaviorTarget(TargetCharacter) || !IsActorInsideDetectionRadius(TargetCharacter))
	{
		if (!IsCurrentTargetRecentDamagedThreat(TargetCharacter))
		{
			TargetCharacter = FindBestBehaviorTarget();
			CurrentBehaviorTarget = TargetCharacter;
		}
	}

	if (!IsValid(TargetCharacter))
	{
		SetBehaviorState(EProtoNonPlayerBehaviorState::Idle);
		StopMovement();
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

	TArray<AActor*> CharacterActors;
	UGameplayStatics::GetAllActorsOfClass(World, AProtoCharacter::StaticClass(), CharacterActors);

	AProtoCharacter* BestTarget = nullptr;
	float BestDistanceSquared = TNumericLimits<float>::Max();

	for (AActor* CharacterActor : CharacterActors)
	{
		AProtoCharacter* CandidateCharacter = Cast<AProtoCharacter>(CharacterActor);
		if (!IsValidBehaviorTarget(CandidateCharacter) || !IsActorInsideDetectionRadius(CandidateCharacter))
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
		StopMovement();
		return;
	}

	const UProtoBehaviorComponent* ControlledBehavior = GetControlledBehaviorComponent();
	const AActor* ControlledActor = GetPawn();
	if (!IsValid(ControlledBehavior) || !IsValid(ControlledActor))
	{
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
		const float PreferredDistance = ControlledBehavior->GetPreferredCombatDistance();
		const float Distance = FVector::Dist(ControlledActor->GetActorLocation(), TargetCharacter->GetActorLocation());

		if (Distance > PreferredDistance + HoldDistanceTolerance || IsActorPastMaximumCombatDistance(TargetCharacter))
		{
			SetBehaviorState(EProtoNonPlayerBehaviorState::Approaching);
			MoveToActor(TargetCharacter, FMath::Max(PreferredDistance, 50.f), true, true, true, nullptr, true);
			return;
		}

		SetBehaviorState(EProtoNonPlayerBehaviorState::HoldingDistance);
		StopMovement();
		return;
	}

	if (ShouldWarnActor(TargetCharacter))
	{
		SetBehaviorState(EProtoNonPlayerBehaviorState::Warning);
		StopMovement();
		return;
	}

	CurrentBehaviorTarget.Reset();
	SetBehaviorState(EProtoNonPlayerBehaviorState::Idle);
	StopMovement();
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
			MoveToLocation(ProjectedLocation.Location, FleeAcceptanceRadius, true, true, true, true);
			return;
		}
	}

	MoveToLocation(DesiredLocation, FleeAcceptanceRadius, true, true, true, true);
}

bool AProtoNonPlayerController::IsCurrentTargetRecentDamagedThreat(AActor* CandidateActor) const
{
	if (!IsValid(CandidateActor) || CurrentBehaviorTarget.Get() != CandidateActor || !GetWorld())
	{
		return false;
	}

	return GetWorld()->GetTimeSeconds() - LastDamagedThreatTime <= DamagedThreatMemoryTime;
}

