// Sarillo Creative Co.

#include "World/Travel/ProtoTravelDoor.h"

#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/Events/ProtoEventData.h"
#include "Kismet/GameplayStatics.h"
#include "World/Access/ProtoAccessComponent.h"

AProtoTravelDoor::AProtoTravelDoor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
	SetRootComponent(SceneRoot);

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>("DoorMesh");
	DoorMesh->SetupAttachment(SceneRoot);
	DoorMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	DoorMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactCollision = CreateDefaultSubobject<UBoxComponent>("ContactCollision");
	ContactCollision->SetupAttachment(SceneRoot);
	ContactCollision->SetBoxExtent(FVector(60.f, 20.f, 100.f));
	ContactCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ContactCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
	AccessComponent = CreateDefaultSubobject<UProtoAccessComponent>("AccessComponent");
}

void AProtoTravelDoor::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->SetContactableData(ContactableData);
	}

	if (IsValid(AccessComponent))
	{
		AccessComponent->SetAccessData(AccessData, true);
	}

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->OnContacted.AddUniqueDynamic(this, &ThisClass::HandleContacted);
	}

	RefreshContactState();
}

void AProtoTravelDoor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	if (IsValid(ContactableComponent))
	{
		ContactableComponent->SetContactableData(ContactableData);
	}
	RefreshContactState();
}

void AProtoTravelDoor::HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor)
{
	(void)ContactedComponent;
	Travel(ContactingActor);
}

FName AProtoTravelDoor::GetWorldStateId() const
{
	return WorldStateId.IsNone() ? GetFName() : WorldStateId;
}

FProtoSavedTravelDoorActorState AProtoTravelDoor::MakeTravelDoorSaveData() const
{
	FProtoSavedTravelDoorActorState SaveData;
	SaveData.WorldStateId = GetWorldStateId();
	if (IsValid(AccessComponent))
	{
		SaveData.AccessState = AccessComponent->MakeSaveData();
	}
	return SaveData;
}

void AProtoTravelDoor::ApplyTravelDoorSaveData(const FProtoSavedTravelDoorActorState& SaveData)
{
	if (IsValid(AccessComponent))
	{
		AccessComponent->ApplySaveData(SaveData.AccessState);
	}
	RefreshContactState();
}

void AProtoTravelDoor::RefreshContactState()
{
	if (!IsValid(ContactableComponent))
	{
		return;
	}

	ContactableComponent->ApplyContactableData();

	const bool bHasContactData = IsValid(ContactableComponent->GetContactableData());
	const FText ContactName = bHasContactData && !ContactableComponent->GetDisplayName().IsEmpty()
		? ContactableComponent->GetDisplayName()
		: DisplayName;
	FText ActionText = bHasContactData && !ContactableComponent->GetActionText().IsEmpty()
		? ContactableComponent->GetActionText()
		: OpenActionText;
	FText DetailText = FText::GetEmpty();
	if (IsValid(AccessComponent))
	{
		if (AccessComponent->ShouldShowIllegalPrompt() && !AccessComponent->GetIllegalActionText().IsEmpty())
		{
			ActionText = AccessComponent->GetIllegalActionText();
		}

		DetailText = AccessComponent->GetPromptDetailText();
	}

	ContactableComponent->SetRuntimeContactInfo(
		EProtoContactableType::Door,
		ContactName,
		ActionText,
		DetailText,
		!bHasContactData || ContactableComponent->CanContact());
}

bool AProtoTravelDoor::Travel(AActor* ContactingActor)
{
	AProtoPlayerController* ProtoPlayerController = nullptr;
	if (const APawn* ContactingPawn = Cast<APawn>(ContactingActor))
	{
		ProtoPlayerController = Cast<AProtoPlayerController>(ContactingPawn->GetController());
	}

	if (DestinationMapName.IsNone())
	{
		if (IsValid(ProtoPlayerController))
		{
			ProtoPlayerController->QueueGameplayPopupMessage(NSLOCTEXT("ProtoTravelDoor", "MissingDestination", "This door goes nowhere."));
		}
		return false;
	}

	if (IsValid(AccessComponent))
	{
		const FProtoAccessResult AccessResult = AccessComponent->TryAccess(ContactingActor);
		RefreshContactState();
		if (!AccessResult.bAllowed)
		{
			if (IsValid(ProtoPlayerController) && AccessResult.bCanAttemptLock)
			{
				ProtoPlayerController->ShowLockPopup(AccessComponent, ContactableComponent);
			}
			else if (IsValid(ProtoPlayerController) && !AccessResult.Message.IsEmpty())
			{
				ProtoPlayerController->QueueGameplayPopupMessage(AccessResult.Message);
			}
			return false;
		}
	}

	if (IsValid(EventToRecordOnTravel))
	{
		AProtoPlayer* Player = Cast<AProtoPlayer>(ContactingActor);
		AProtoPlayerState* PlayerState = IsValid(Player) ? Player->GetPlayerState<AProtoPlayerState>() : nullptr;
		UProtoEventComponent* EventComponent = IsValid(PlayerState) ? PlayerState->GetEventComponent() : nullptr;
		if (IsValid(EventComponent))
		{
			EventComponent->RecordEvent(EventToRecordOnTravel, Player, this);
		}
	}

	if (IsValid(ProtoPlayerController))
	{
		ProtoPlayerController->PrepareTravelSnapshot();
	}

	if (bAutoSaveBeforeTravel && IsValid(ProtoPlayerController))
	{
		ProtoPlayerController->TryAutoSave(EProtoAutoSaveReason::Travel);
	}

	const FString Options = !DestinationArrivalTag.IsValid()
		? FString()
		: FString::Printf(TEXT("Portal=%s"), *DestinationArrivalTag.ToString());
	UGameplayStatics::OpenLevel(this, DestinationMapName, true, Options);
	return true;
}
