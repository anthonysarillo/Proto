// Sarillo Creative Co.

#include "Characters/Components/ProtoEquipmentComponent.h"

#include "Characters/ProtoCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoItemData.h"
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
	else if (IsValid(FallbackWeaponData))
	{
		EquipWeapon(FallbackWeaponData);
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
	NotifyEquipmentChanged();
	RefreshWeaponVisual(IsValid(OwningCharacter) ? OwningCharacter->IsWeaponReadyVisualActive() : false);

	UE_LOG(LogTemp, Log, TEXT("Equipped weapon data: %s."), *GetNameSafe(WeaponData));
	return true;
}

void UProtoEquipmentComponent::UnequipWeapon()
{
	if (IsValid(FallbackWeaponData) && EquippedWeaponData != FallbackWeaponData)
	{
		EquipWeapon(FallbackWeaponData);
		return;
	}

	EquippedWeaponData = nullptr;
	if (IsValid(WeaponVisualComponent))
	{
		WeaponVisualComponent->SetStaticMesh(nullptr);
		WeaponVisualComponent->SetVisibility(false);
	}

	NotifyEquippedWeaponChanged();
	NotifyEquipmentChanged();
}

bool UProtoEquipmentComponent::EquipArmor(UProtoArmorData* ArmorData)
{
	if (!IsValid(ArmorData))
	{
		return false;
	}

	switch (ArmorData->ArmorSlot)
	{
	case EProtoArmorSlot::Body:
		EquippedBodyArmorData = ArmorData;
		EquippedFullBodyArmorData = nullptr;
		break;

	case EProtoArmorSlot::Headwear:
		if (IsValid(EquippedFullBodyArmorData))
		{
			UE_LOG(LogTemp, Warning, TEXT("Equip armor failed: %s cannot be equipped while full body armor %s is equipped."),
				*GetNameSafe(ArmorData),
				*GetNameSafe(EquippedFullBodyArmorData));
			return false;
		}
		EquippedHeadwearData = ArmorData;
		break;

	case EProtoArmorSlot::FullBody:
		EquippedFullBodyArmorData = ArmorData;
		EquippedBodyArmorData = nullptr;
		EquippedHeadwearData = nullptr;
		break;

	default:
		return false;
	}

	NotifyEquipmentChanged();
	UE_LOG(LogTemp, Log, TEXT("Equipped armor data: %s."), *GetNameSafe(ArmorData));
	return true;
}

void UProtoEquipmentComponent::UnequipArmor(UProtoArmorData* ArmorData)
{
	if (!IsValid(ArmorData))
	{
		return;
	}

	bool bChanged = false;

	if (EquippedBodyArmorData == ArmorData)
	{
		EquippedBodyArmorData = nullptr;
		bChanged = true;
	}

	if (EquippedHeadwearData == ArmorData)
	{
		EquippedHeadwearData = nullptr;
		bChanged = true;
	}

	if (EquippedFullBodyArmorData == ArmorData)
	{
		EquippedFullBodyArmorData = nullptr;
		bChanged = true;
	}

	if (bChanged)
	{
		NotifyEquipmentChanged();
		UE_LOG(LogTemp, Log, TEXT("Unequipped armor data: %s."), *GetNameSafe(ArmorData));
	}
}

void UProtoEquipmentComponent::SetWeaponReadyVisual(bool bReady)
{
	RefreshWeaponVisual(bReady);
}

bool UProtoEquipmentComponent::IsItemEquipped(const UProtoItemData* ItemData) const
{
	return IsValid(ItemData)
		&& (EquippedWeaponData.Get() == ItemData
			|| EquippedBodyArmorData.Get() == ItemData
			|| EquippedHeadwearData.Get() == ItemData
			|| EquippedFullBodyArmorData.Get() == ItemData);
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

void UProtoEquipmentComponent::NotifyEquipmentChanged()
{
	OnEquipmentChanged.Broadcast();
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
		UE_LOG(LogTemp, Warning, TEXT("Weapon visual attach skipped for %s: %s socket name is None."),
			*GetNameSafe(EquippedWeaponData),
			bReady ? TEXT("ready") : TEXT("holstered"));
		return;
	}

	if (!CharacterMesh->DoesSocketExist(SocketName))
	{
		UE_LOG(LogTemp, Warning, TEXT("Weapon visual attach skipped for %s: socket %s does not exist on mesh %s."),
			*GetNameSafe(EquippedWeaponData),
			*SocketName.ToString(),
			*GetNameSafe(CharacterMesh->GetSkeletalMeshAsset()));
		return;
	}

	EnsureWeaponVisualComponent();
	if (!IsValid(WeaponVisualComponent))
	{
		return;
	}

	const FTransform RelativeTransform = bReady
		? EquippedWeaponData->ReadyRelativeTransform
		: EquippedWeaponData->HolsteredRelativeTransform;

	WeaponVisualComponent->SetStaticMesh(EquippedWeaponData->WorldMesh);
	WeaponVisualComponent->AttachToComponent(CharacterMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);
	WeaponVisualComponent->SetRelativeTransform(RelativeTransform);
	WeaponVisualComponent->SetVisibility(true);

	if (bLogWeaponVisualAttachment)
	{
		UE_LOG(LogTemp, Log, TEXT("Weapon visual attached: Weapon=%s Mesh=%s State=%s Socket=%s RelativeLocation=%s RelativeRotation=%s RelativeScale=%s."),
			*GetNameSafe(EquippedWeaponData),
			*GetNameSafe(EquippedWeaponData->WorldMesh),
			bReady ? TEXT("Ready") : TEXT("Holstered"),
			*SocketName.ToString(),
			*RelativeTransform.GetLocation().ToString(),
			*RelativeTransform.GetRotation().Rotator().ToString(),
			*RelativeTransform.GetScale3D().ToString());
	}
}
