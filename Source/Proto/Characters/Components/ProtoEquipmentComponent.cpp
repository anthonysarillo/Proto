// Sarillo Creative Co.

#include "Characters/Components/ProtoEquipmentComponent.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Components/ProtoInventoryComponent.h"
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
	EquippedWeaponClipAmmo = WeaponData->UsesAmmo() && WeaponData->bStartWithFullClip ? WeaponData->Capacity : 0;
	NotifyEquippedWeaponChanged();
	NotifyWeaponAmmoChanged();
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
	EquippedWeaponClipAmmo = 0;
	if (IsValid(WeaponVisualComponent))
	{
		WeaponVisualComponent->SetStaticMesh(nullptr);
		WeaponVisualComponent->SetVisibility(false);
	}

	NotifyEquippedWeaponChanged();
	NotifyWeaponAmmoChanged();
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

int32 UProtoEquipmentComponent::GetEquippedWeaponReserveAmmo() const
{
	if (!CanEquippedWeaponUseAmmo() || !IsValid(OwningCharacter))
	{
		return 0;
	}

	const UProtoInventoryComponent* CharacterInventory = OwningCharacter->GetInventoryComponent();
	return IsValid(CharacterInventory) ? CharacterInventory->CountAmmo(EquippedWeaponData->AmmoItemType) : 0;
}

bool UProtoEquipmentComponent::CanEquippedWeaponUseAmmo() const
{
	return IsValid(EquippedWeaponData) && EquippedWeaponData->UsesAmmo();
}

bool UProtoEquipmentComponent::CanFireEquippedWeapon() const
{
	return !CanEquippedWeaponUseAmmo() || EquippedWeaponClipAmmo > 0;
}

bool UProtoEquipmentComponent::ConsumeEquippedWeaponAmmo(int32 Quantity)
{
	if (Quantity <= 0)
	{
		return false;
	}

	if (!CanEquippedWeaponUseAmmo())
	{
		return true;
	}

	if (EquippedWeaponClipAmmo < Quantity)
	{
		return false;
	}

	EquippedWeaponClipAmmo -= Quantity;
	NotifyWeaponAmmoChanged();

	UE_LOG(LogTemp, Log, TEXT("Weapon ammo consumed: Weapon=%s Clip=%d Reserve=%d."),
		*GetNameSafe(EquippedWeaponData),
		EquippedWeaponClipAmmo,
		GetEquippedWeaponReserveAmmo());

	return true;
}

bool UProtoEquipmentComponent::CanReloadEquippedWeapon() const
{
	return CanEquippedWeaponUseAmmo()
		&& EquippedWeaponClipAmmo < EquippedWeaponData->Capacity
		&& GetEquippedWeaponReserveAmmo() > 0;
}

bool UProtoEquipmentComponent::ReloadEquippedWeaponFromInventory()
{
	if (!CanReloadEquippedWeapon() || !IsValid(OwningCharacter))
	{
		return false;
	}

	UProtoInventoryComponent* CharacterInventory = OwningCharacter->GetInventoryComponent();
	if (!IsValid(CharacterInventory))
	{
		return false;
	}

	const int32 NeededAmmo = EquippedWeaponData->Capacity - EquippedWeaponClipAmmo;
	const int32 RemovedAmmo = CharacterInventory->RemoveAmmo(EquippedWeaponData->AmmoItemType, NeededAmmo);
	if (RemovedAmmo <= 0)
	{
		return false;
	}

	EquippedWeaponClipAmmo += RemovedAmmo;
	NotifyWeaponAmmoChanged();

	UE_LOG(LogTemp, Log, TEXT("Weapon reloaded: Weapon=%s Clip=%d Reserve=%d Removed=%d."),
		*GetNameSafe(EquippedWeaponData),
		EquippedWeaponClipAmmo,
		GetEquippedWeaponReserveAmmo(),
		RemovedAmmo);

	return true;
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

void UProtoEquipmentComponent::NotifyWeaponAmmoChanged()
{
	OnWeaponAmmoChanged.Broadcast(EquippedWeaponData, EquippedWeaponClipAmmo, GetEquippedWeaponReserveAmmo());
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
