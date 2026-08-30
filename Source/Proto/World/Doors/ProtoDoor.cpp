// Sarillo Creative Co.

#include "World/Doors/ProtoDoor.h"

#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Contact/ProtoContactTypes.h"
#include "GameFramework/Pawn.h"
#include "World/Access/ProtoAccessComponent.h"

AProtoDoor::AProtoDoor()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	DoorHinge = CreateDefaultSubobject<USceneComponent>(TEXT("DoorHinge"));
	DoorHinge->SetupAttachment(SceneRoot);

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	DoorMesh->SetupAttachment(DoorHinge);
	DoorMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	DoorMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ContactCollision"));
	ContactCollision->SetupAttachment(SceneRoot);
	ContactCollision->SetBoxExtent(FVector(60.f, 40.f, 100.f));
	ContactCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ContactCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>(TEXT("ContactableComponent"));
	AccessComponent = CreateDefaultSubobject<UProtoAccessComponent>(TEXT("AccessComponent"));
}

void AProtoDoor::BeginPlay()
{
	Super::BeginPlay();

	ClosedHingeRotation = IsValid(DoorHinge) ? DoorHinge->GetRelativeRotation() : FRotator::ZeroRotator;
	ClosedMeshLocation = IsValid(DoorMesh) ? DoorMesh->GetRelativeLocation() : FVector::ZeroVector;

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->SetContactableData(ContactableData);
		ContactableComponent->OnContacted.AddUniqueDynamic(this, &ThisClass::HandleContacted);
	}

	if (IsValid(AccessComponent))
	{
		AccessComponent->SetAccessData(AccessData, true);
	}

	SetOpen(bStartsOpen, true);
	RefreshContactState();
}

void AProtoDoor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (FMath::IsNearlyEqual(CurrentOpenAlpha, TargetOpenAlpha, 0.001f))
	{
		CurrentOpenAlpha = TargetOpenAlpha;
		SetActorTickEnabled(false);
		ApplyDoorMotion(CurrentOpenAlpha);
		return;
	}

	CurrentOpenAlpha = FMath::FInterpTo(CurrentOpenAlpha, TargetOpenAlpha, DeltaSeconds, OpenCloseSpeed);
	ApplyDoorMotion(CurrentOpenAlpha);
}

void AProtoDoor::SetOpen(bool bNewOpen, bool bInstant)
{
	bOpen = bNewOpen;
	TargetOpenAlpha = bOpen ? 1.f : 0.f;

	if (bInstant)
	{
		CurrentOpenAlpha = TargetOpenAlpha;
		ApplyDoorMotion(CurrentOpenAlpha);
		SetActorTickEnabled(false);
	}
	else
	{
		SetActorTickEnabled(true);
	}

	RefreshContactState();
}

void AProtoDoor::ToggleOpen()
{
	if (bOpen && !bCanClose)
	{
		return;
	}

	SetOpen(!bOpen, false);
}

FName AProtoDoor::GetWorldStateId() const
{
	return WorldStateId.IsNone() ? GetFName() : WorldStateId;
}

FProtoSavedDoorActorState AProtoDoor::MakeDoorSaveData() const
{
	FProtoSavedDoorActorState SaveData;
	SaveData.WorldStateId = GetWorldStateId();
	SaveData.bOpen = bOpen;
	if (IsValid(AccessComponent))
	{
		SaveData.AccessState = AccessComponent->MakeSaveData();
	}
	return SaveData;
}

void AProtoDoor::ApplyDoorSaveData(const FProtoSavedDoorActorState& SaveData)
{
	if (IsValid(AccessComponent))
	{
		AccessComponent->ApplySaveData(SaveData.AccessState);
	}

	SetOpen(SaveData.bOpen, true);
}

void AProtoDoor::HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor)
{
	(void)ContactedComponent;

	if (!CanUseDoor(ContactingActor))
	{
		return;
	}

	ToggleOpen();
}

void AProtoDoor::RefreshContactState()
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
	FText ActionText = bOpen ? CloseActionText : OpenActionText;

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

void AProtoDoor::ApplyDoorMotion(float OpenAlpha)
{
	const float ClampedAlpha = FMath::Clamp(OpenAlpha, 0.f, 1.f);
	if (OpenMode == EProtoDoorOpenMode::Rotate)
	{
		if (IsValid(DoorHinge))
		{
			FRotator NewRotation = ClosedHingeRotation;
			NewRotation.Yaw += OpenYawDegrees * ClampedAlpha;
			DoorHinge->SetRelativeRotation(NewRotation);
		}
		return;
	}

	if (IsValid(DoorMesh))
	{
		DoorMesh->SetRelativeLocation(ClosedMeshLocation + SlideOpenOffset * ClampedAlpha);
	}
}

bool AProtoDoor::CanUseDoor(AActor* ContactingActor)
{
	if (!IsValid(AccessComponent))
	{
		return true;
	}

	const FProtoAccessResult AccessResult = AccessComponent->TryAccess(ContactingActor);
	RefreshContactState();
	if (AccessResult.bAllowed)
	{
		return true;
	}

	AProtoPlayerController* ProtoPlayerController = nullptr;
	if (const APawn* ContactingPawn = Cast<APawn>(ContactingActor))
	{
		ProtoPlayerController = Cast<AProtoPlayerController>(ContactingPawn->GetController());
	}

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
