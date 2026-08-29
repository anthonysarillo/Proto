// Sarillo Creative Co.

#include "FunctionLibraries/ProtoCrimeFunctionLibrary.h"

#include "Characters/Creature/ProtoCreature.h"
#include "Characters/NonPlayer/ProtoNonPlayer.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/World/ProtoNonPlayerData.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "CollisionQueryParams.h"
#include "Subsystems/ProtoWorldRegistrySubsystem.h"

FProtoCrimeReportResult UProtoCrimeFunctionLibrary::ReportCrime(
	UObject* WorldContextObject,
	AActor* CriminalActor,
	AActor* CrimeTargetActor,
	FGameplayTag OwnerTribe,
	UProtoEventData* WitnessedEvent,
	UProtoEventData* UnwitnessedEvent,
	float WitnessRadius,
	bool bRequireLineOfSight,
	bool bAlertWitnesses,
	EProtoCrimeWitnessReaction WitnessReaction)
{
	FProtoCrimeReportResult Result;
	if (!IsValid(WorldContextObject) || !IsValid(CriminalActor))
	{
		return Result;
	}

	UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull) : nullptr;
	if (!IsValid(World))
	{
		World = CriminalActor->GetWorld();
	}

	UProtoWorldRegistrySubsystem* RegistrySubsystem = IsValid(World)
		? World->GetSubsystem<UProtoWorldRegistrySubsystem>()
		: nullptr;

	TArray<AActor*> Witnesses;
	if (IsValid(RegistrySubsystem))
	{
		for (AProtoCharacter* CandidateCharacter : RegistrySubsystem->GetRegisteredCharacters())
		{
			if (CanWitnessCrime(CandidateCharacter, CriminalActor, CrimeTargetActor, OwnerTribe, WitnessRadius, bRequireLineOfSight))
			{
				Witnesses.Add(CandidateCharacter);
			}
		}
	}

	Result.WitnessCount = Witnesses.Num();
	Result.bWasWitnessed = Result.WitnessCount > 0;
	Result.Witnesses.Reset();
	for (AActor* WitnessActor : Witnesses)
	{
		Result.Witnesses.Add(WitnessActor);
	}

	UProtoEventData* EventToRecord = Result.bWasWitnessed ? WitnessedEvent : UnwitnessedEvent;
	if (IsValid(EventToRecord))
	{
		RecordCrimeEvent(CriminalActor, CrimeTargetActor, EventToRecord);
		Result.bCrimeRecorded = true;
	}

	if (bAlertWitnesses)
	{
		for (AActor* WitnessActor : Witnesses)
		{
			AlertWitness(WitnessActor, CriminalActor, WitnessReaction);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Crime reported: Criminal=%s Target=%s OwnerTribe=%s Witnessed=%s Witnesses=%d Reaction=%d Event=%s."),
		*GetNameSafe(CriminalActor),
		*GetNameSafe(CrimeTargetActor),
		*OwnerTribe.ToString(),
		Result.bWasWitnessed ? TEXT("true") : TEXT("false"),
		Result.WitnessCount,
		static_cast<int32>(WitnessReaction),
		*GetNameSafe(EventToRecord));

	return Result;
}

FGameplayTag UProtoCrimeFunctionLibrary::GetActorTribeTag(const AActor* Actor)
{
	if (const AProtoNonPlayer* NonPlayer = Cast<AProtoNonPlayer>(Actor))
	{
		const UProtoNonPlayerData* NonPlayerData = NonPlayer->GetNonPlayerData();
		if (IsValid(NonPlayerData) && NonPlayerData->TribeTag.IsValid())
		{
			return NonPlayerData->TribeTag;
		}
	}

	if (const AProtoCharacter* Character = Cast<AProtoCharacter>(Actor))
	{
		const UProtoEnemyData* EnemyData = Character->GetCombatEnemyData();
		return IsValid(EnemyData) ? EnemyData->TribeTag : FGameplayTag();
	}

	return FGameplayTag();
}

bool UProtoCrimeFunctionLibrary::CanWitnessCrime(
	const AActor* WitnessActor,
	const AActor* CriminalActor,
	const AActor* CrimeTargetActor,
	FGameplayTag OwnerTribe,
	float WitnessRadius,
	bool bRequireLineOfSight)
{
	const AProtoCharacter* WitnessCharacter = Cast<AProtoCharacter>(WitnessActor);
	if (!IsValid(WitnessCharacter) || !IsValid(CriminalActor) || WitnessActor == CriminalActor || WitnessActor == CrimeTargetActor || WitnessCharacter->IsDead())
	{
		return false;
	}

	if (OwnerTribe.IsValid())
	{
		const FGameplayTag WitnessTribe = GetActorTribeTag(WitnessActor);
		if (!WitnessTribe.MatchesTagExact(OwnerTribe))
		{
			return false;
		}
	}

	if (WitnessRadius > 0.f)
	{
		const FVector CrimeLocation = IsValid(CrimeTargetActor) ? CrimeTargetActor->GetActorLocation() : CriminalActor->GetActorLocation();
		if (FVector::DistSquared(WitnessActor->GetActorLocation(), CrimeLocation) > FMath::Square(WitnessRadius))
		{
			return false;
		}
	}

	return !bRequireLineOfSight || HasLineOfSightToCrime(WitnessActor, CriminalActor, CrimeTargetActor);
}

bool UProtoCrimeFunctionLibrary::HasLineOfSightToCrime(const AActor* WitnessActor, const AActor* CriminalActor, const AActor* CrimeTargetActor)
{
	const UWorld* World = IsValid(WitnessActor) ? WitnessActor->GetWorld() : nullptr;
	if (!IsValid(World) || !IsValid(CriminalActor))
	{
		return false;
	}

	const FVector Start = WitnessActor->GetActorLocation() + FVector(0.f, 0.f, 50.f);
	const FVector CrimeLocation = IsValid(CrimeTargetActor) ? CrimeTargetActor->GetActorLocation() : CriminalActor->GetActorLocation();
	const FVector End = CrimeLocation + FVector(0.f, 0.f, 50.f);

	FHitResult Hit;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ProtoCrimeWitnessTrace), false);
	QueryParams.AddIgnoredActor(WitnessActor);

	const bool bHit = World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, QueryParams);
	return !bHit || Hit.GetActor() == CrimeTargetActor || Hit.GetActor() == CriminalActor;
}

void UProtoCrimeFunctionLibrary::RecordCrimeEvent(AActor* CriminalActor, AActor* CrimeTargetActor, UProtoEventData* EventData)
{
	AProtoPlayer* Player = Cast<AProtoPlayer>(CriminalActor);
	AProtoPlayerState* PlayerState = IsValid(Player) ? Player->GetPlayerState<AProtoPlayerState>() : nullptr;
	UProtoEventComponent* EventComponent = IsValid(PlayerState) ? PlayerState->GetEventComponent() : nullptr;
	if (IsValid(EventComponent))
	{
		EventComponent->RecordEvent(EventData, CriminalActor, CrimeTargetActor);
	}
}

void UProtoCrimeFunctionLibrary::AlertWitness(AActor* WitnessActor, AActor* CriminalActor, EProtoCrimeWitnessReaction WitnessReaction)
{
	if (WitnessReaction == EProtoCrimeWitnessReaction::Ignore)
	{
		return;
	}

	APawn* WitnessPawn = Cast<APawn>(WitnessActor);
	AProtoNonPlayerController* NonPlayerController = IsValid(WitnessPawn)
		? Cast<AProtoNonPlayerController>(WitnessPawn->GetController())
		: nullptr;
	if (!IsValid(NonPlayerController))
	{
		return;
	}

	switch (WitnessReaction)
	{
	case EProtoCrimeWitnessReaction::Warn:
		NonPlayerController->NotifyCrimeWarningTarget(CriminalActor);
		break;
	case EProtoCrimeWitnessReaction::Flee:
		NonPlayerController->NotifyCrimeFleeTarget(CriminalActor);
		break;
	case EProtoCrimeWitnessReaction::Attack:
		NonPlayerController->NotifyCrimeAttackTarget(CriminalActor);
		break;
	case EProtoCrimeWitnessReaction::Ignore:
	default:
		break;
	}
}
