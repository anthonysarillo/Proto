// Sarillo Creative Co.

#include "World/Rest/ProtoRestActor.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Characters/Player/Core/ProtoPlayerController.h"

AProtoRestActor::AProtoRestActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	RestMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RestMesh"));
	RestMesh->SetupAttachment(SceneRoot);
	RestMesh->SetCollisionProfileName(TEXT("BlockAll"));

	ContactCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ContactCollision"));
	ContactCollision->SetupAttachment(SceneRoot);
	ContactCollision->SetBoxExtent(FVector(120.f, 60.f, 60.f));
	ContactCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ContactCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	ContactCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>(TEXT("ContactableComponent"));
}

void AProtoRestActor::BeginPlay()
{
	Super::BeginPlay();
	RefreshContactInfo();

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->OnContacted.AddUniqueDynamic(this, &ThisClass::HandleContacted);
	}
}

void AProtoRestActor::HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor)
{
	AProtoPlayerController* PlayerController = IsValid(ContactingActor)
		? Cast<AProtoPlayerController>(ContactingActor->GetInstigatorController())
		: nullptr;
	if (!IsValid(PlayerController))
	{
		return;
	}

	if (bOwned)
	{
		PlayerController->QueueGameplayPopupMessage(OwnedFailureText);
		return;
	}

	PlayerController->ShowRestMenuPopup();
}

void AProtoRestActor::RefreshContactInfo()
{
	if (!IsValid(ContactableComponent))
	{
		return;
	}

	if (IsValid(ContactableData))
	{
		ContactableComponent->SetContactableData(ContactableData);
		return;
	}

	ContactableComponent->SetRuntimeContactInfo(
		EProtoContactableType::Rest,
		DisplayName,
		SleepActionText,
		PromptDetailText,
		true);
}
