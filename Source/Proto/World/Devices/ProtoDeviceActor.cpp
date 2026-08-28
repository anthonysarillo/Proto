// Sarillo Creative Co.

#include "World/Devices/ProtoDeviceActor.h"

#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/Devices/ProtoDeviceData.h"
#include "World/Access/ProtoAccessComponent.h"

AProtoDeviceActor::AProtoDeviceActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	DeviceMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DeviceMesh"));
	DeviceMesh->SetupAttachment(SceneRoot);
	DeviceMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	DeviceMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ContactCollision"));
	ContactCollision->SetupAttachment(SceneRoot);
	ContactCollision->SetBoxExtent(FVector(80.f, 40.f, 80.f));
	ContactCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ContactCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>(TEXT("ContactableComponent"));
	AccessComponent = CreateDefaultSubobject<UProtoAccessComponent>(TEXT("AccessComponent"));
}

void AProtoDeviceActor::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->SetContactableData(ContactableData);
		ContactableComponent->OnContacted.AddUniqueDynamic(this, &ThisClass::HandleContacted);
	}

	if (IsValid(AccessComponent))
	{
		AccessComponent->SetAccessData(AccessData, true);
	}

	RefreshContactState();
}

void AProtoDeviceActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->SetContactableData(ContactableData);
	}

	RefreshContactState();
}

bool AProtoDeviceActor::IsOptionUsed(FName OptionId) const
{
	return !OptionId.IsNone() && UsedOptionIds.Contains(OptionId);
}

void AProtoDeviceActor::MarkOptionUsed(FName OptionId)
{
	if (!OptionId.IsNone())
	{
		UsedOptionIds.AddUnique(OptionId);
	}
}

FName AProtoDeviceActor::GetWorldStateId() const
{
	return WorldStateId.IsNone() ? GetFName() : WorldStateId;
}

FProtoSavedDeviceActorState AProtoDeviceActor::MakeDeviceSaveData() const
{
	FProtoSavedDeviceActorState SaveData;
	SaveData.WorldStateId = GetWorldStateId();
	SaveData.UsedOptionIds = UsedOptionIds;
	if (IsValid(AccessComponent))
	{
		SaveData.AccessState = AccessComponent->MakeSaveData();
	}
	return SaveData;
}

void AProtoDeviceActor::ApplyDeviceSaveData(const FProtoSavedDeviceActorState& SaveData)
{
	UsedOptionIds = SaveData.UsedOptionIds;
	if (IsValid(AccessComponent))
	{
		AccessComponent->ApplySaveData(SaveData.AccessState);
	}
	RefreshContactState();
}

void AProtoDeviceActor::HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor)
{
	(void)ContactedComponent;

	AProtoPlayer* Player = Cast<AProtoPlayer>(ContactingActor);
	AProtoPlayerController* PlayerController = IsValid(Player) ? Player->GetProtoPlayerController() : nullptr;
	if (IsValid(PlayerController))
	{
		PlayerController->ShowDevicePopup(this);
	}
}

void AProtoDeviceActor::RefreshContactState()
{
	if (!IsValid(ContactableComponent))
	{
		return;
	}

	ContactableComponent->ApplyContactableData();

	const bool bHasContactData = IsValid(ContactableComponent->GetContactableData());
	const FText ContactName = bHasContactData && !ContactableComponent->GetDisplayName().IsEmpty()
		? ContactableComponent->GetDisplayName()
		: (IsValid(DeviceData) && !DeviceData->DisplayName.IsEmpty() ? DeviceData->DisplayName : DisplayName);
	FText ActionText = bHasContactData && !ContactableComponent->GetActionText().IsEmpty()
		? ContactableComponent->GetActionText()
		: UseActionText;
	FText DetailText = bHasContactData ? ContactableComponent->GetPromptDetailText() : FText::GetEmpty();

	if (IsValid(AccessComponent))
	{
		if (AccessComponent->ShouldShowIllegalPrompt() && !AccessComponent->GetIllegalActionText().IsEmpty())
		{
			ActionText = AccessComponent->GetIllegalActionText();
		}

		if (AccessComponent->IsLocked() || AccessComponent->ShouldShowIllegalPrompt())
		{
			DetailText = AccessComponent->GetPromptDetailText();
		}
	}

	ContactableComponent->SetRuntimeContactInfo(
		EProtoContactableType::Device,
		ContactName,
		ActionText,
		DetailText,
		!bHasContactData || ContactableComponent->CanContact());
}
