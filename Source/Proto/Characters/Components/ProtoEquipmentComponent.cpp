// Sarillo Creative Co.

#include "Characters/Components/ProtoEquipmentComponent.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "GAS/Attributes/ProtoAttributeSet.h"

UProtoEquipmentComponent::UProtoEquipmentComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoEquipmentComponent::BeginPlay()
{
	Super::BeginPlay();

	OwningCharacter = Cast<AProtoCharacter>(GetOwner());
	RefreshArmorAttributes();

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
	EquippedWeaponCondition = WeaponData->MaxCondition > 0.f
		? FMath::Clamp(WeaponData->StartingCondition, 0.f, WeaponData->MaxCondition)
		: -1.f;
	NotifyEquippedWeaponChanged();
	NotifyWeaponAmmoChanged();
	NotifyWeaponConditionChanged();
	NotifyEquipmentChanged();
	RefreshWeaponVisual(IsValid(OwningCharacter) ? OwningCharacter->IsWeaponReadyVisualActive() : false);

	UE_LOG(LogTemp, Log, TEXT("Equipped weapon data: %s."), *GetNameSafe(WeaponData));
	return true;
}

bool UProtoEquipmentComponent::EquipWeaponFromInventoryEntry(const FProtoInventoryEntry& InventoryEntry)
{
	UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(InventoryEntry.ItemData);
	if (!IsValid(WeaponData))
	{
		return false;
	}

	EquippedWeaponData = WeaponData;
	EquippedWeaponCondition = WeaponData->MaxCondition > 0.f
		? FMath::Clamp(InventoryEntry.Condition >= 0.f ? InventoryEntry.Condition : WeaponData->StartingCondition, 0.f, WeaponData->MaxCondition)
		: -1.f;
	if (WeaponData->UsesAmmo())
	{
		EquippedWeaponClipAmmo = InventoryEntry.ClipAmmo != INDEX_NONE
			? FMath::Clamp(InventoryEntry.ClipAmmo, 0, WeaponData->Capacity)
			: (WeaponData->bStartWithFullClip ? WeaponData->Capacity : 0);
	}
	else
	{
		EquippedWeaponClipAmmo = 0;
	}

	NotifyEquippedWeaponChanged();
	NotifyWeaponAmmoChanged();
	NotifyWeaponConditionChanged();
	NotifyEquipmentChanged();
	RefreshWeaponVisual(IsValid(OwningCharacter) ? OwningCharacter->IsWeaponReadyVisualActive() : false);

	UE_LOG(LogTemp, Log, TEXT("Equipped weapon from inventory: %s Clip=%d Reserve=%d."),
		*GetNameSafe(WeaponData),
		EquippedWeaponClipAmmo,
		GetEquippedWeaponReserveAmmo());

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
	EquippedWeaponCondition = -1.f;
	if (IsValid(WeaponVisualComponent))
	{
		WeaponVisualComponent->SetStaticMesh(nullptr);
		WeaponVisualComponent->SetVisibility(false);
	}

	NotifyEquippedWeaponChanged();
	NotifyWeaponAmmoChanged();
	NotifyWeaponConditionChanged();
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

	RefreshArmorAttributes();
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
		RefreshArmorAttributes();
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
	return !IsEquippedWeaponBroken() && (!CanEquippedWeaponUseAmmo() || EquippedWeaponClipAmmo > 0);
}

float UProtoEquipmentComponent::GetEquippedWeaponMaxCondition() const
{
	return IsValid(EquippedWeaponData) ? EquippedWeaponData->MaxCondition : 0.f;
}

bool UProtoEquipmentComponent::IsEquippedWeaponBroken() const
{
	return IsValid(EquippedWeaponData)
		&& EquippedWeaponData->MaxCondition > 0.f
		&& EquippedWeaponCondition <= 0.f;
}

bool UProtoEquipmentComponent::DamageEquippedWeaponCondition(float DamageAmount)
{
	if (!IsValid(EquippedWeaponData) || EquippedWeaponData->MaxCondition <= 0.f || DamageAmount <= 0.f)
	{
		return false;
	}

	EquippedWeaponCondition = FMath::Clamp(EquippedWeaponCondition - DamageAmount, 0.f, EquippedWeaponData->MaxCondition);
	if (IsValid(OwningCharacter))
	{
		if (UProtoInventoryComponent* CharacterInventory = OwningCharacter->GetInventoryComponent())
		{
			CharacterInventory->SetItemCondition(EquippedWeaponData, EquippedWeaponCondition);
		}
	}

	NotifyWeaponConditionChanged();

	UE_LOG(LogTemp, Log, TEXT("Weapon condition damaged: Weapon=%s Condition=%.2f/%.2f Loss=%.2f."),
		*GetNameSafe(EquippedWeaponData),
		EquippedWeaponCondition,
		EquippedWeaponData->MaxCondition,
		DamageAmount);

	return true;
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
	if (IsValid(OwningCharacter))
	{
		if (UProtoInventoryComponent* CharacterInventory = OwningCharacter->GetInventoryComponent())
		{
			CharacterInventory->SetWeaponClipAmmo(EquippedWeaponData, EquippedWeaponClipAmmo);
		}
	}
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
	CharacterInventory->SetWeaponClipAmmo(EquippedWeaponData, EquippedWeaponClipAmmo);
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

void UProtoEquipmentComponent::NotifyWeaponConditionChanged()
{
	OnWeaponConditionChanged.Broadcast(EquippedWeaponData, EquippedWeaponCondition, GetEquippedWeaponMaxCondition());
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

void UProtoEquipmentComponent::RefreshArmorAttributes()
{
	if (!IsValid(OwningCharacter))
	{
		return;
	}

	UProtoAttributeSet* AttributeSet = OwningCharacter->GetAttributeSet();
	if (!IsValid(AttributeSet))
	{
		return;
	}

	float DamageResistance = 0.f;
	float DamageThreshold = 0.f;

	if (IsValid(EquippedFullBodyArmorData))
	{
		DamageResistance += EquippedFullBodyArmorData->DamageResistance;
		DamageThreshold += EquippedFullBodyArmorData->DamageThreshold;
	}
	else
	{
		if (IsValid(EquippedBodyArmorData))
		{
			DamageResistance += EquippedBodyArmorData->DamageResistance;
			DamageThreshold += EquippedBodyArmorData->DamageThreshold;
		}

		if (IsValid(EquippedHeadwearData))
		{
			DamageResistance += EquippedHeadwearData->DamageResistance;
			DamageThreshold += EquippedHeadwearData->DamageThreshold;
		}
	}

	AttributeSet->SetDamageResistance(FMath::Clamp(DamageResistance, 0.f, 0.8f));
	AttributeSet->SetDamageThreshold(FMath::Max(0.f, DamageThreshold));

	UE_LOG(LogTemp, Log, TEXT("Armor attributes refreshed: Character=%s DR=%.2f DT=%.2f."),
		*GetNameSafe(OwningCharacter),
		AttributeSet->GetDamageResistance(),
		AttributeSet->GetDamageThreshold());
}
