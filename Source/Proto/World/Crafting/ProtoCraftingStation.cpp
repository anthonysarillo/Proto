// Sarillo Creative Co.

#include "World/Crafting/ProtoCraftingStation.h"

#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactableData.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/Crafting/ProtoCraftingSpecData.h"
#include "Data/Items/ProtoItemData.h"

AProtoCraftingStation::AProtoCraftingStation()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StationMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StationMesh"));
	StationMesh->SetupAttachment(SceneRoot);
	StationMesh->SetCollisionProfileName(TEXT("BlockAll"));

	ContactCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ContactCollision"));
	ContactCollision->SetupAttachment(SceneRoot);
	ContactCollision->SetBoxExtent(FVector(120.f, 80.f, 80.f));
	ContactCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ContactCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	ContactCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>(TEXT("ContactableComponent"));
}

void AProtoCraftingStation::BeginPlay()
{
	Super::BeginPlay();
	RefreshContactInfo();

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->OnContacted.AddUniqueDynamic(this, &ThisClass::HandleContacted);
	}
}

void AProtoCraftingStation::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	RefreshContactInfo();
}

bool AProtoCraftingStation::SupportsCraftingSpec(const UProtoCraftingSpecData* SpecData) const
{
	if (!IsValid(SpecData) || !IsValid(SpecData->CraftedItemData.Get()))
	{
		return false;
	}

	return SupportedCraftedItemCategories.IsEmpty()
		|| SupportedCraftedItemCategories.Contains(SpecData->CraftedItemData->ItemCategory);
}

void AProtoCraftingStation::HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor)
{
	(void)ContactedComponent;

	AProtoPlayer* Player = Cast<AProtoPlayer>(ContactingActor);
	if (IsValid(Player))
	{
		if (AProtoPlayerController* PlayerController = Player->GetProtoPlayerController())
		{
			PlayerController->ShowCraftingMenu(this);
		}

		K2_OnCraftingStationContacted(Player);
	}
}

void AProtoCraftingStation::RefreshContactInfo()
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
		EProtoContactableType::Crafting,
		DisplayName,
		OpenActionText,
		PromptDetailText,
		true);
}
