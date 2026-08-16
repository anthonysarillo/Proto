// Sarillo Creative Co.

#include "Characters/Components/ProtoEquipmentComponent.h"

#include "Characters/ProtoCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Data/Items/ProtoWeaponData.h"

UProtoEquipmentComponent::UProtoEquipmentComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoEquipmentComponent::BeginPlay()
{
	Super::BeginPlay();

	OwningCharacter = Cast<AProtoCharacter>(GetOwner());
	if (IsValid(StartingWeaponData))
	{
		EquipWeapon(StartingWeaponData);
	}
	else
	{
		NotifyEquippedWeaponChanged();
	}
}

bool UProtoEquipmentComponent::EquipWeapon(UProtoWeaponData* WeaponData)
{
	if (!IsValid(WeaponData))
	{
		return false;
	}

	EquippedWeaponData = WeaponData;
	NotifyEquippedWeaponChanged();
	RefreshWeaponVisual(IsValid(OwningCharacter) ? OwningCharacter->IsWeaponReadyVisualActive() : false);

	UE_LOG(LogTemp, Log, TEXT("Equipped weapon data: %s."), *GetNameSafe(WeaponData));
	return true;
}

void UProtoEquipmentComponent::UnequipWeapon()
{
	EquippedWeaponData = nullptr;
	NotifyEquippedWeaponChanged();

	if (IsValid(WeaponVisualComponent))
	{
		WeaponVisualComponent->SetStaticMesh(nullptr);
		WeaponVisualComponent->SetVisibility(false);
	}
}

void UProtoEquipmentComponent::SetWeaponReadyVisual(bool bReady)
{
	RefreshWeaponVisual(bReady);
}

void UProtoEquipmentComponent::NotifyEquippedWeaponChanged()
{
	OnEquippedWeaponChanged.Broadcast(EquippedWeaponData);

	if (!IsValid(OwningCharacter))
	{
		return;
	}

	OwningCharacter->HandleEquippedWeaponChanged(EquippedWeaponData);
}

void UProtoEquipmentComponent::EnsureWeaponVisualComponent()
{
	if (IsValid(WeaponVisualComponent) || !IsValid(GetOwner()))
	{
		return;
	}

	WeaponVisualComponent = NewObject<UStaticMeshComponent>(GetOwner(), TEXT("WeaponVisualComponent"));
	WeaponVisualComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WeaponVisualComponent->SetGenerateOverlapEvents(false);
	WeaponVisualComponent->SetVisibility(false);
	WeaponVisualComponent->RegisterComponent();
}

void UProtoEquipmentComponent::RefreshWeaponVisual(bool bReady)
{
	if (!IsValid(OwningCharacter) || !IsValid(EquippedWeaponData) || !IsValid(EquippedWeaponData->WorldMesh))
	{
		if (IsValid(WeaponVisualComponent))
		{
			WeaponVisualComponent->SetStaticMesh(nullptr);
			WeaponVisualComponent->SetVisibility(false);
		}
		return;
	}

	USkeletalMeshComponent* CharacterMesh = OwningCharacter->GetMesh();
	if (!IsValid(CharacterMesh))
	{
		return;
	}

	const FName SocketName = bReady ? EquippedWeaponData->ReadySocketName : EquippedWeaponData->HolsteredSocketName;
	if (SocketName == NAME_None)
	{
		return;
	}

	EnsureWeaponVisualComponent();
	if (!IsValid(WeaponVisualComponent))
	{
		return;
	}

	WeaponVisualComponent->SetStaticMesh(EquippedWeaponData->WorldMesh);
	WeaponVisualComponent->AttachToComponent(CharacterMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);
	WeaponVisualComponent->SetRelativeTransform(bReady
		? EquippedWeaponData->ReadyRelativeTransform
		: EquippedWeaponData->HolsteredRelativeTransform);
	WeaponVisualComponent->SetVisibility(true);
}
