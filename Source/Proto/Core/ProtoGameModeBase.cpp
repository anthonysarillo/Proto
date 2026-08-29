// Sarillo Creative Co.


#include "Core/ProtoGameModeBase.h"

#include "Characters/Player/Core/ProtoPlayerController.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "GameplayTagContainer.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/ProtoSaveSubsystem.h"
#include "World/Travel/ProtoTravelArrivalPoint.h"

AActor* AProtoGameModeBase::ChoosePlayerStart_Implementation(AController* Player)
{
	const FString PortalOption = UGameplayStatics::ParseOption(OptionsString, TEXT("Portal"));
	if (PortalOption.IsEmpty())
	{
		if (AActor* DefaultPlayerStart = ChooseDefaultPlayerStartIgnoringTravelArrivals(Player))
		{
			return DefaultPlayerStart;
		}

		return Super::ChoosePlayerStart_Implementation(Player);
	}

	const FName RequestedArrivalName(*PortalOption);
	const FGameplayTag RequestedArrivalTag = FGameplayTag::RequestGameplayTag(RequestedArrivalName, false);
	for (TActorIterator<AProtoTravelArrivalPoint> It(GetWorld()); It; ++It)
	{
		AProtoTravelArrivalPoint* ArrivalPoint = *It;
		if (IsValid(ArrivalPoint) && ArrivalPoint->GetArrivalTag().MatchesTagExact(RequestedArrivalTag))
		{
			UE_LOG(LogTemp, Log, TEXT("Proto travel spawning at arrival point %s for portal %s."),
				*GetNameSafe(ArrivalPoint),
				*RequestedArrivalName.ToString());
			return ArrivalPoint;
		}
	}

	for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
	{
		APlayerStart* PlayerStart = *It;
		if (IsValid(PlayerStart) && PlayerStart->PlayerStartTag == RequestedArrivalName)
		{
			UE_LOG(LogTemp, Log, TEXT("Proto travel spawning at PlayerStart %s for portal %s."),
				*GetNameSafe(PlayerStart),
				*RequestedArrivalName.ToString());
			return PlayerStart;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Proto travel arrival point not found for portal %s. Falling back to default player start."),
		*RequestedArrivalName.ToString());
	if (AActor* DefaultPlayerStart = ChooseDefaultPlayerStartIgnoringTravelArrivals(Player))
	{
		return DefaultPlayerStart;
	}

	return Super::ChoosePlayerStart_Implementation(Player);
}

AActor* AProtoGameModeBase::ChooseDefaultPlayerStartIgnoringTravelArrivals(AController* Player) const
{
	(void)Player;

	UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return nullptr;
	}

	for (TActorIterator<APlayerStart> It(World); It; ++It)
	{
		APlayerStart* PlayerStart = *It;
		if (IsValid(PlayerStart) && !PlayerStart->IsA<AProtoTravelArrivalPoint>())
		{
			UE_LOG(LogTemp, Log, TEXT("Proto default spawning at PlayerStart %s."), *GetNameSafe(PlayerStart));
			return PlayerStart;
		}
	}

	return nullptr;
}

void AProtoGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (!IsValid(SaveSubsystem))
	{
		return;
	}

	AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(UGameplayStatics::GetPlayerController(this, 0));
	if (!IsValid(ProtoPlayerController))
	{
		return;
	}

	FString PendingSlotName;
	if (SaveSubsystem->ConsumePendingLoadSlot(PendingSlotName))
	{
		SaveSubsystem->LoadSave(ProtoPlayerController, PendingSlotName);
		return;
	}

	if (SaveSubsystem->HasPendingTravelSnapshot())
	{
		SaveSubsystem->ApplyPendingTravelSnapshot(ProtoPlayerController);
	}
}
