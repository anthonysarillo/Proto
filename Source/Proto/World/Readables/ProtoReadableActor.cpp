// Sarillo Creative Co.

#include "World/Readables/ProtoReadableActor.h"

#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/Items/ProtoCollectibleData.h"

AProtoReadableActor::AProtoReadableActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	ReadableMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ReadableMesh"));
	ReadableMesh->SetupAttachment(SceneRoot);
	ReadableMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ReadableMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ContactCollision"));
	ContactCollision->SetupAttachment(SceneRoot);
	ContactCollision->SetBoxExtent(FVector(60.f, 40.f, 30.f));
	ContactCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ContactCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>(TEXT("ContactableComponent"));
}

void AProtoReadableActor::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->SetContactableData(ContactableData);
		ContactableComponent->OnContacted.AddUniqueDynamic(this, &ThisClass::HandleContacted);
	}

	RefreshContactState();
}

void AProtoReadableActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->SetContactableData(ContactableData);
	}

	RefreshContactState();
}

void AProtoReadableActor::HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor)
{
	(void)ContactedComponent;

	AProtoPlayer* Player = Cast<AProtoPlayer>(ContactingActor);
	AProtoPlayerController* PlayerController = IsValid(Player) ? Player->GetProtoPlayerController() : nullptr;
	if (IsValid(PlayerController))
	{
		PlayerController->ShowReadablePopup(ReadableData);
	}
}

void AProtoReadableActor::RefreshContactState()
{
	if (!IsValid(ContactableComponent))
	{
		return;
	}

	ContactableComponent->ApplyContactableData();

	if (IsValid(ReadableMesh) && IsValid(ReadableData) && IsValid(ReadableData->WorldMesh))
	{
		ReadableMesh->SetStaticMesh(ReadableData->WorldMesh);
	}

	const bool bHasContactData = IsValid(ContactableComponent->GetContactableData());
	const FText ContactName = bHasContactData && !ContactableComponent->GetDisplayName().IsEmpty()
		? ContactableComponent->GetDisplayName()
		: (IsValid(ReadableData) && !ReadableData->DisplayName.IsEmpty() ? ReadableData->DisplayName : DisplayName);
	const FText ActionText = bHasContactData && !ContactableComponent->GetActionText().IsEmpty()
		? ContactableComponent->GetActionText()
		: ReadActionText;
	const FText DetailText = bHasContactData
		? ContactableComponent->GetPromptDetailText()
		: (IsValid(ReadableData) ? ReadableData->Description : FText::GetEmpty());
	const bool bCanRead = !bHasContactData || ContactableComponent->CanContact();

	ContactableComponent->SetRuntimeContactInfo(
		EProtoContactableType::Readable,
		ContactName,
		ActionText,
		DetailText,
		bCanRead);
}
