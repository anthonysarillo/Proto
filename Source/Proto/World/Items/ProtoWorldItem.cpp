// Sarillo Creative Co.

#include "World/Items/ProtoWorldItem.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Contact/ProtoContactableComponent.h"
#include "Contact/ProtoContactTypes.h"
#include "Data/Items/ProtoItemData.h"

AProtoWorldItem::AProtoWorldItem()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
	SetRootComponent(SceneRoot);

	ContactCollision = CreateDefaultSubobject<USphereComponent>("ContactCollision");
	ContactCollision->SetupAttachment(SceneRoot);
	ContactCollision->InitSphereRadius(72.f);
	ContactCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ContactCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ContactCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>("ItemMesh");
	ItemMesh->SetupAttachment(SceneRoot);
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ItemMesh->SetCollisionResponseToAllChannels(ECR_Block);

	ContactableComponent = CreateDefaultSubobject<UProtoContactableComponent>("ContactableComponent");
}

void AProtoWorldItem::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplyItemData();
}

void AProtoWorldItem::BeginPlay()
{
	Super::BeginPlay();

	ApplyItemData();

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->OnContacted.AddUniqueDynamic(this, &ThisClass::HandleContacted);
	}
}

void AProtoWorldItem::ApplyItemData()
{
	if (!IsValid(ItemData))
	{
		if (IsValid(ItemMesh))
		{
			ItemMesh->SetStaticMesh(nullptr);
		}

		if (IsValid(ContactableComponent))
		{
			ContactableComponent->SetRuntimeContactInfo(
				EProtoContactableType::Pickup,
				NSLOCTEXT("ProtoWorldItem", "MissingItemDisplayName", "Missing Item"),
				PickupActionText,
				FText::GetEmpty(),
				false);
		}
		return;
	}

	if (IsValid(ItemMesh))
	{
		ItemMesh->SetStaticMesh(ItemData->WorldMesh);
	}

	if (IsValid(ContactableComponent))
	{
		ContactableComponent->SetRuntimeContactInfo(
			EProtoContactableType::Pickup,
			ItemData->DisplayName,
			PickupActionText,
			ItemData->MakeContactDetailText(),
			true);
	}
}

void AProtoWorldItem::HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor)
{
	if (!IsValid(ItemData) || !IsValid(ContactingActor))
	{
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("World item contacted for pickup: %s x%d by %s."),
		*ItemData->DisplayName.ToString(),
		Quantity,
		*GetNameSafe(ContactingActor));

	if (bDestroyOnContact)
	{
		Destroy();
	}
}
