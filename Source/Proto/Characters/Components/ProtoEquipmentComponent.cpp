// Sarillo Creative Co.

#include "Characters/Components/ProtoEquipmentComponent.h"

#include "AbilitySystemComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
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

	RefreshArmorVisuals();
}

bool UProtoEquipmentComponent::EquipWeapon(UProtoWeaponData* WeaponData)
{
	if (!IsValid(WeaponData))
	{
		return false;
	}

	if (!MeetsWeaponEquipRequirements(WeaponData))
	{
		return false;
	}

	if (EquippedWeaponData != WeaponData)
	{
		ApplyEquipmentModifiers(EquippedWeaponData, -1);
		RemoveActiveWeaponGameplayEffects();
		ApplyEquipmentModifiers(WeaponData, 1);
		ApplyWeaponGameplayEffects(WeaponData);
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

	if (!MeetsWeaponEquipRequirements(WeaponData))
	{
		return false;
	}

	if (EquippedWeaponData != WeaponData)
	{
		ApplyEquipmentModifiers(EquippedWeaponData, -1);
		RemoveActiveWeaponGameplayEffects();
		ApplyEquipmentModifiers(WeaponData, 1);
		ApplyWeaponGameplayEffects(WeaponData);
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

	ApplyEquipmentModifiers(EquippedWeaponData, -1);
	RemoveActiveWeaponGameplayEffects();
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

	FProtoInventoryEntry InventoryEntry;
	InventoryEntry.ItemData = ArmorData;
	InventoryEntry.Quantity = 1;
	InventoryEntry.Condition = ArmorData->MaxCondition > 0.f
		? FMath::Clamp(ArmorData->StartingCondition, 0.f, ArmorData->MaxCondition)
		: -1.f;
	return EquipArmorFromInventoryEntry(InventoryEntry);
}

bool UProtoEquipmentComponent::EquipArmorFromInventoryEntry(const FProtoInventoryEntry& InventoryEntry)
{
	UProtoArmorData* ArmorData = Cast<UProtoArmorData>(InventoryEntry.ItemData);
	if (!IsValid(ArmorData))
	{
		return false;
	}

	const float NewCondition = ArmorData->MaxCondition > 0.f
		? FMath::Clamp(InventoryEntry.Condition >= 0.f ? InventoryEntry.Condition : ArmorData->StartingCondition, 0.f, ArmorData->MaxCondition)
		: -1.f;

	if (ArmorData->ArmorSlot == EProtoArmorSlot::None)
	{
		return false;
	}

	if (ArmorData->ArmorSlot == EProtoArmorSlot::Headwear && IsValid(EquippedFullBodyArmorData))
	{
		UE_LOG(LogTemp, Warning, TEXT("Equip armor failed: %s cannot be equipped while full body armor %s is equipped."),
			*GetNameSafe(ArmorData),
			*GetNameSafe(EquippedFullBodyArmorData));
		return false;
	}

	ApplyAllEquippedArmorModifiers(-1);
	RemoveActiveArmorGameplayEffects();
	switch (ArmorData->ArmorSlot)
	{
	case EProtoArmorSlot::Body:
		EquippedBodyArmorData = ArmorData;
		EquippedBodyArmorCondition = NewCondition;
		EquippedFullBodyArmorData = nullptr;
		EquippedFullBodyArmorCondition = -1.f;
		break;

	case EProtoArmorSlot::Headwear:
		EquippedHeadwearData = ArmorData;
		EquippedHeadwearCondition = NewCondition;
		break;

	case EProtoArmorSlot::FullBody:
		EquippedFullBodyArmorData = ArmorData;
		EquippedFullBodyArmorCondition = NewCondition;
		EquippedBodyArmorData = nullptr;
		EquippedBodyArmorCondition = -1.f;
		EquippedHeadwearData = nullptr;
		EquippedHeadwearCondition = -1.f;
		break;

	default:
		ApplyAllEquippedArmorModifiers(1);
		return false;
	}

	ApplyAllEquippedArmorModifiers(1);
	ApplyAllEquippedArmorGameplayEffects();
	RefreshArmorAttributes();
	RefreshArmorVisuals();
	NotifyEquipmentChanged();
	UE_LOG(LogTemp, Log, TEXT("Equipped armor data: %s Condition=%.2f/%.2f."),
		*GetNameSafe(ArmorData),
		NewCondition,
		ArmorData->MaxCondition);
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
		EquippedBodyArmorCondition = -1.f;
		bChanged = true;
	}

	if (EquippedHeadwearData == ArmorData)
	{
		EquippedHeadwearData = nullptr;
		EquippedHeadwearCondition = -1.f;
		bChanged = true;
	}

	if (EquippedFullBodyArmorData == ArmorData)
	{
		EquippedFullBodyArmorData = nullptr;
		EquippedFullBodyArmorCondition = -1.f;
		bChanged = true;
	}

	if (bChanged)
	{
		RemoveActiveArmorGameplayEffects();
		ApplyEquipmentModifiers(ArmorData, -1);
		ApplyAllEquippedArmorGameplayEffects();
		RefreshArmorAttributes();
		RefreshArmorVisuals();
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

float UProtoEquipmentComponent::GetEquippedWeaponConditionPercent() const
{
	const float MaxCondition = GetEquippedWeaponMaxCondition();
	if (MaxCondition <= 0.f)
	{
		return 1.f;
	}

	return FMath::Clamp(EquippedWeaponCondition / MaxCondition, 0.f, 1.f);
}

float UProtoEquipmentComponent::GetLowestEquippedArmorConditionPercent() const
{
	float LowestConditionPercent = 1.f;
	bool bHasConditionArmor = false;

	auto ConsumeArmorCondition = [&LowestConditionPercent, &bHasConditionArmor](const UProtoArmorData* ArmorData, float ArmorCondition)
	{
		if (!IsValid(ArmorData) || ArmorData->MaxCondition <= 0.f)
		{
			return;
		}

		bHasConditionArmor = true;
		LowestConditionPercent = FMath::Min(LowestConditionPercent, FMath::Clamp(ArmorCondition / ArmorData->MaxCondition, 0.f, 1.f));
	};

	if (IsValid(EquippedFullBodyArmorData))
	{
		ConsumeArmorCondition(EquippedFullBodyArmorData, EquippedFullBodyArmorCondition);
	}
	else
	{
		ConsumeArmorCondition(EquippedBodyArmorData, EquippedBodyArmorCondition);
		ConsumeArmorCondition(EquippedHeadwearData, EquippedHeadwearCondition);
	}

	return bHasConditionArmor ? LowestConditionPercent : 1.f;
}

void UProtoEquipmentComponent::GetEquippedArmorDefenseStats(float& OutDamageResistance, float& OutDamageThreshold) const
{
	OutDamageResistance = 0.f;
	OutDamageThreshold = 0.f;

	auto ConsumeArmorDefense = [&OutDamageResistance, &OutDamageThreshold, this](const UProtoArmorData* ArmorData, float ArmorCondition)
	{
		if (!IsValid(ArmorData))
		{
			return;
		}

		OutDamageResistance += ArmorData->DamageResistance * GetArmorDamageResistanceMultiplier(ArmorData, ArmorCondition);
		OutDamageThreshold += ArmorData->DamageThreshold * GetArmorDamageThresholdMultiplier(ArmorData, ArmorCondition);
	};

	if (IsValid(EquippedFullBodyArmorData))
	{
		ConsumeArmorDefense(EquippedFullBodyArmorData, EquippedFullBodyArmorCondition);
	}
	else
	{
		ConsumeArmorDefense(EquippedBodyArmorData, EquippedBodyArmorCondition);
		ConsumeArmorDefense(EquippedHeadwearData, EquippedHeadwearCondition);
	}

	OutDamageResistance = FMath::Clamp(OutDamageResistance, 0.f, 0.8f);
	OutDamageThreshold = FMath::Max(0.f, OutDamageThreshold);
}

float UProtoEquipmentComponent::GetEquippedWeaponLowConditionAlpha() const
{
	const float ConditionPercent = GetEquippedWeaponConditionPercent();
	return ConditionPercent >= 0.25f ? 0.f : (0.25f - ConditionPercent) / 0.25f;
}

float UProtoEquipmentComponent::GetEquippedWeaponConditionPerformanceMultiplier() const
{
	return IsEquippedWeaponBroken() ? 0.f : 1.f;
}

float UProtoEquipmentComponent::GetEffectiveEquippedWeaponSpread() const
{
	if (!IsValid(EquippedWeaponData))
	{
		return 0.f;
	}

	const float LowConditionAlpha = GetEquippedWeaponLowConditionAlpha();
	const float SpreadMultiplier = FMath::Lerp(1.f, FMath::Max(1.f, EquippedWeaponData->ZeroConditionSpreadMultiplier), LowConditionAlpha);
	float PerkSpreadMultiplier = 1.f;
	if (IsValid(OwningCharacter))
	{
		const AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(OwningCharacter);
		const AProtoPlayerState* ProtoPlayerState = OwningCharacter->GetPlayerState<AProtoPlayerState>();
		const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetPerkComponent() : nullptr;
		const bool bAiming = IsValid(ProtoPlayer) && ProtoPlayer->IsAiming();
		const bool bMoving = OwningCharacter->GetVelocity().SizeSquared2D() > FMath::Square(10.f);
		PerkSpreadMultiplier = IsValid(PerkComponent) ? PerkComponent->GetSpreadMultiplier(EquippedWeaponData, bAiming, bMoving) : 1.f;
	}

	const float BodySpreadMultiplier = IsValid(OwningCharacter) ? OwningCharacter->GetBodyPartWeaponSpreadMultiplier() : 1.f;
	return FMath::Max(0.f, EquippedWeaponData->Spread * SpreadMultiplier * BodySpreadMultiplier * FMath::Max(0.f, PerkSpreadMultiplier));
}

float UProtoEquipmentComponent::GetEffectiveEquippedWeaponReloadTime() const
{
	if (!IsValid(EquippedWeaponData))
	{
		return 0.f;
	}

	const float LowConditionAlpha = GetEquippedWeaponLowConditionAlpha();
	const float ReloadTimeMultiplier = FMath::Lerp(1.f, FMath::Max(1.f, EquippedWeaponData->ZeroConditionReloadTimeMultiplier), LowConditionAlpha);
	float PerkReloadTimeMultiplier = 1.f;
	if (IsValid(OwningCharacter))
	{
		const AProtoPlayerState* ProtoPlayerState = OwningCharacter->GetPlayerState<AProtoPlayerState>();
		const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetPerkComponent() : nullptr;
		PerkReloadTimeMultiplier = IsValid(PerkComponent) ? PerkComponent->GetReloadTimeMultiplier() : 1.f;
	}

	const float BodyReloadTimeMultiplier = IsValid(OwningCharacter) ? OwningCharacter->GetBodyPartReloadTimeMultiplier() : 1.f;
	return FMath::Max(0.f, EquippedWeaponData->ReloadTime * ReloadTimeMultiplier * BodyReloadTimeMultiplier * FMath::Max(0.f, PerkReloadTimeMultiplier));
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

bool UProtoEquipmentComponent::DamageEquippedArmorCondition(float IncomingDamage)
{
	if (IncomingDamage <= 0.f)
	{
		return false;
	}

	bool bChanged = false;
	if (IsValid(EquippedFullBodyArmorData))
	{
		bChanged |= DamageArmorCondition(EquippedFullBodyArmorData, EquippedFullBodyArmorCondition, IncomingDamage);
	}
	else
	{
		bChanged |= DamageArmorCondition(EquippedBodyArmorData, EquippedBodyArmorCondition, IncomingDamage);
		bChanged |= DamageArmorCondition(EquippedHeadwearData, EquippedHeadwearCondition, IncomingDamage);
	}

	if (bChanged)
	{
		RefreshArmorAttributes();
		NotifyEquipmentChanged();
	}

	return bChanged;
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

FProtoSavedEquipmentState UProtoEquipmentComponent::MakeSaveData() const
{
	FProtoSavedEquipmentState SaveData;
	SaveData.EquippedWeaponData = EquippedWeaponData;
	SaveData.EquippedWeaponLoadedAmmo = EquippedWeaponClipAmmo;
	SaveData.EquippedWeaponCondition = EquippedWeaponCondition;
	SaveData.EquippedBodyArmorData = EquippedBodyArmorData;
	SaveData.EquippedBodyArmorCondition = EquippedBodyArmorCondition;
	SaveData.EquippedHeadwearData = EquippedHeadwearData;
	SaveData.EquippedHeadwearCondition = EquippedHeadwearCondition;
	SaveData.EquippedFullBodyArmorData = EquippedFullBodyArmorData;
	SaveData.EquippedFullBodyArmorCondition = EquippedFullBodyArmorCondition;
	return SaveData;
}

void UProtoEquipmentComponent::ApplySaveData(const FProtoSavedEquipmentState& SaveData)
{
	ApplyEquipmentModifiers(EquippedWeaponData, -1);
	ApplyAllEquippedArmorModifiers(-1);
	RemoveActiveWeaponGameplayEffects();
	RemoveActiveArmorGameplayEffects();

	EquippedWeaponData = nullptr;
	EquippedWeaponClipAmmo = 0;
	EquippedWeaponCondition = -1.f;
	EquippedBodyArmorData = nullptr;
	EquippedBodyArmorCondition = -1.f;
	EquippedHeadwearData = nullptr;
	EquippedHeadwearCondition = -1.f;
	EquippedFullBodyArmorData = nullptr;
	EquippedFullBodyArmorCondition = -1.f;

	UProtoInventoryComponent* CharacterInventory = IsValid(OwningCharacter) ? OwningCharacter->GetInventoryComponent() : nullptr;

	if (UProtoWeaponData* SavedWeaponData = SaveData.EquippedWeaponData.LoadSynchronous())
	{
		FProtoInventoryEntry InventoryEntry;
		if (IsValid(CharacterInventory) && CharacterInventory->GetInventoryEntry(SavedWeaponData, InventoryEntry))
		{
			EquipWeaponFromInventoryEntry(InventoryEntry);
		}
		else
		{
			InventoryEntry.ItemData = SavedWeaponData;
			InventoryEntry.Quantity = 1;
			InventoryEntry.ClipAmmo = SaveData.EquippedWeaponLoadedAmmo;
			InventoryEntry.Condition = SaveData.EquippedWeaponCondition;
			EquipWeaponFromInventoryEntry(InventoryEntry);
		}
	}
	else if (IsValid(FallbackWeaponData))
	{
		EquipWeapon(FallbackWeaponData);
	}
	else
	{
		NotifyEquippedWeaponChanged();
		NotifyWeaponAmmoChanged();
		NotifyWeaponConditionChanged();
	}

	auto EquipSavedArmor = [this, CharacterInventory](UProtoArmorData* SavedArmorData, float SavedCondition)
	{
		if (!IsValid(SavedArmorData))
		{
			return;
		}

		FProtoInventoryEntry InventoryEntry;
		if (!(IsValid(CharacterInventory) && CharacterInventory->GetInventoryEntry(SavedArmorData, InventoryEntry)))
		{
			InventoryEntry.ItemData = SavedArmorData;
			InventoryEntry.Quantity = 1;
			InventoryEntry.Condition = SavedCondition;
		}

		EquipArmorFromInventoryEntry(InventoryEntry);
	};

	EquipSavedArmor(SaveData.EquippedFullBodyArmorData.LoadSynchronous(), SaveData.EquippedFullBodyArmorCondition);
	if (!IsValid(EquippedFullBodyArmorData))
	{
		EquipSavedArmor(SaveData.EquippedBodyArmorData.LoadSynchronous(), SaveData.EquippedBodyArmorCondition);
		EquipSavedArmor(SaveData.EquippedHeadwearData.LoadSynchronous(), SaveData.EquippedHeadwearCondition);
	}

	RefreshArmorAttributes();
	RefreshArmorVisuals();
	NotifyEquipmentChanged();
	RefreshWeaponVisual(IsValid(OwningCharacter) ? OwningCharacter->IsWeaponReadyVisualActive() : false);
}

void UProtoEquipmentComponent::ApplyEquipmentModifiers(const UProtoWeaponData* WeaponData, int32 Sign)
{
	if (!IsValid(WeaponData) || Sign == 0 || !IsValid(OwningCharacter))
	{
		return;
	}

	AProtoPlayerState* ProtoPlayerState = nullptr;
	if (const APawn* OwnerPawn = Cast<APawn>(OwningCharacter))
	{
		ProtoPlayerState = OwnerPawn->GetPlayerState<AProtoPlayerState>();
	}

	if (!IsValid(ProtoPlayerState))
	{
		return;
	}

	if (UProtoHumanComponent* HumanComponent = ProtoPlayerState->GetHumanComponent())
	{
		for (const FProtoHumanAttributeModifier& HumanModifier : WeaponData->HumanModifiers)
		{
			HumanComponent->AddModifierDelta(HumanModifier.HumanAttribute, HumanModifier.ModifierDelta * Sign);
		}
	}

	if (UProtoTalentComponent* TalentComponent = ProtoPlayerState->GetTalentComponent())
	{
		for (const FProtoTalentModifier& TalentModifier : WeaponData->TalentModifiers)
		{
			TalentComponent->AddTalentModifierDelta(TalentModifier.TalentData, TalentModifier.ModifierDelta * Sign);
		}
	}
}

void UProtoEquipmentComponent::ApplyEquipmentModifiers(const UProtoArmorData* ArmorData, int32 Sign)
{
	if (!IsValid(ArmorData) || Sign == 0 || !IsValid(OwningCharacter))
	{
		return;
	}

	AProtoPlayerState* ProtoPlayerState = nullptr;
	if (const APawn* OwnerPawn = Cast<APawn>(OwningCharacter))
	{
		ProtoPlayerState = OwnerPawn->GetPlayerState<AProtoPlayerState>();
	}

	if (!IsValid(ProtoPlayerState))
	{
		return;
	}

	if (UProtoHumanComponent* HumanComponent = ProtoPlayerState->GetHumanComponent())
	{
		for (const FProtoHumanAttributeModifier& HumanModifier : ArmorData->HumanModifiers)
		{
			HumanComponent->AddModifierDelta(HumanModifier.HumanAttribute, HumanModifier.ModifierDelta * Sign);
		}
	}

	if (UProtoTalentComponent* TalentComponent = ProtoPlayerState->GetTalentComponent())
	{
		for (const FProtoTalentModifier& TalentModifier : ArmorData->TalentModifiers)
		{
			TalentComponent->AddTalentModifierDelta(TalentModifier.TalentData, TalentModifier.ModifierDelta * Sign);
		}
	}
}

void UProtoEquipmentComponent::ApplyAllEquippedArmorModifiers(int32 Sign)
{
	if (IsValid(EquippedFullBodyArmorData))
	{
		ApplyEquipmentModifiers(EquippedFullBodyArmorData, Sign);
		return;
	}

	ApplyEquipmentModifiers(EquippedBodyArmorData, Sign);
	ApplyEquipmentModifiers(EquippedHeadwearData, Sign);
}

void UProtoEquipmentComponent::ApplyGameplayEffects(const TArray<TSubclassOf<UGameplayEffect>>& GameplayEffects, TArray<FActiveGameplayEffectHandle>& OutActiveHandles)
{
	if (!IsValid(OwningCharacter))
	{
		return;
	}

	UAbilitySystemComponent* AbilitySystemComponent = OwningCharacter->GetAbilitySystemComponent();
	if (!IsValid(AbilitySystemComponent))
	{
		return;
	}

	for (TSubclassOf<UGameplayEffect> GameplayEffectClass : GameplayEffects)
	{
		if (!GameplayEffectClass)
		{
			continue;
		}

		const FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
		const FGameplayEffectSpecHandle EffectSpec = AbilitySystemComponent->MakeOutgoingSpec(GameplayEffectClass, 1.f, EffectContext);
		if (EffectSpec.IsValid())
		{
			const FActiveGameplayEffectHandle ActiveHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*EffectSpec.Data.Get());
			if (ActiveHandle.IsValid())
			{
				OutActiveHandles.Add(ActiveHandle);
			}
		}
	}
}

void UProtoEquipmentComponent::RemoveGameplayEffectHandles(TArray<FActiveGameplayEffectHandle>& ActiveHandles)
{
	if (!IsValid(OwningCharacter))
	{
		ActiveHandles.Reset();
		return;
	}

	UAbilitySystemComponent* AbilitySystemComponent = OwningCharacter->GetAbilitySystemComponent();
	if (IsValid(AbilitySystemComponent))
	{
		for (const FActiveGameplayEffectHandle& ActiveHandle : ActiveHandles)
		{
			if (ActiveHandle.IsValid())
			{
				AbilitySystemComponent->RemoveActiveGameplayEffect(ActiveHandle);
			}
		}
	}

	ActiveHandles.Reset();
}

void UProtoEquipmentComponent::ApplyWeaponGameplayEffects(const UProtoWeaponData* WeaponData)
{
	if (IsValid(WeaponData))
	{
		ApplyGameplayEffects(WeaponData->GameplayEffects, ActiveWeaponGameplayEffectHandles);
	}
}

void UProtoEquipmentComponent::RemoveActiveWeaponGameplayEffects()
{
	RemoveGameplayEffectHandles(ActiveWeaponGameplayEffectHandles);
}

void UProtoEquipmentComponent::ApplyAllEquippedArmorGameplayEffects()
{
	if (IsValid(EquippedFullBodyArmorData))
	{
		ApplyGameplayEffects(EquippedFullBodyArmorData->GameplayEffects, ActiveArmorGameplayEffectHandles);
		return;
	}

	if (IsValid(EquippedBodyArmorData))
	{
		ApplyGameplayEffects(EquippedBodyArmorData->GameplayEffects, ActiveArmorGameplayEffectHandles);
	}

	if (IsValid(EquippedHeadwearData))
	{
		ApplyGameplayEffects(EquippedHeadwearData->GameplayEffects, ActiveArmorGameplayEffectHandles);
	}
}

void UProtoEquipmentComponent::RemoveActiveArmorGameplayEffects()
{
	RemoveGameplayEffectHandles(ActiveArmorGameplayEffectHandles);
}

bool UProtoEquipmentComponent::MeetsWeaponEquipRequirements(const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(WeaponData) || !IsValid(OwningCharacter))
	{
		return false;
	}

	const APawn* OwnerPawn = Cast<APawn>(OwningCharacter);
	if (!IsValid(OwnerPawn) || !OwnerPawn->IsPlayerControlled())
	{
		return true;
	}

	const AProtoPlayerState* ProtoPlayerState = OwnerPawn->GetPlayerState<AProtoPlayerState>();
	if (!IsValid(ProtoPlayerState))
	{
		return true;
	}

	if (WeaponData->RequiredMuscle > 0)
	{
		const UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent();
		const int32 RequirementReduction = IsValid(PerkComponent) ? PerkComponent->GetWeaponMuscleRequirementReduction() : 0;
		const int32 EffectiveRequiredMuscle = FMath::Max(0, WeaponData->RequiredMuscle - RequirementReduction);
		const UProtoHumanComponent* HumanComponent = ProtoPlayerState->GetHumanComponent();
		if (EffectiveRequiredMuscle > 0 && (!IsValid(HumanComponent) || HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Muscle) < EffectiveRequiredMuscle))
		{
			UE_LOG(LogTemp, Warning, TEXT("Equip weapon failed: %s requires Muscle %d."),
				*GetNameSafe(WeaponData),
				EffectiveRequiredMuscle);
			return false;
		}
	}

	if (!WeaponData->RequiredTalentId.IsNone() && WeaponData->RequiredTalentValue > 0)
	{
		const UProtoTalentComponent* TalentComponent = ProtoPlayerState->GetTalentComponent();
		if (!IsValid(TalentComponent) || TalentComponent->GetTalentValueById(WeaponData->RequiredTalentId) < WeaponData->RequiredTalentValue)
		{
			UE_LOG(LogTemp, Warning, TEXT("Equip weapon failed: %s requires talent %s %d."),
				*GetNameSafe(WeaponData),
				*WeaponData->RequiredTalentId.ToString(),
				WeaponData->RequiredTalentValue);
			return false;
		}
	}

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

void UProtoEquipmentComponent::RefreshArmorVisuals()
{
	if (IsValid(EquippedFullBodyArmorData))
	{
		ClearArmorVisual(BodyArmorVisualComponent);
		ClearArmorVisual(HeadwearVisualComponent);
		RefreshArmorVisualForData(EquippedFullBodyArmorData, FullBodyArmorVisualComponent, FName(TEXT("FullBodyArmorVisualComponent")));
		return;
	}

	ClearArmorVisual(FullBodyArmorVisualComponent);
	RefreshArmorVisualForData(EquippedBodyArmorData, BodyArmorVisualComponent, FName(TEXT("BodyArmorVisualComponent")));
	RefreshArmorVisualForData(EquippedHeadwearData, HeadwearVisualComponent, FName(TEXT("HeadwearVisualComponent")));
}

void UProtoEquipmentComponent::RefreshArmorVisualForData(UProtoArmorData* ArmorData, TObjectPtr<UStaticMeshComponent>& ArmorVisualComponent, FName ComponentName)
{
	if (!IsValid(OwningCharacter) || !IsValid(ArmorData) || !IsValid(ArmorData->WorldMesh))
	{
		ClearArmorVisual(ArmorVisualComponent);
		return;
	}

	USkeletalMeshComponent* CharacterMesh = OwningCharacter->GetMesh();
	if (!IsValid(CharacterMesh))
	{
		ClearArmorVisual(ArmorVisualComponent);
		return;
	}

	if (ArmorData->EquippedSocketName == NAME_None)
	{
		UE_LOG(LogTemp, Warning, TEXT("Armor visual attach skipped for %s: EquippedSocketName is None."),
			*GetNameSafe(ArmorData));
		ClearArmorVisual(ArmorVisualComponent);
		return;
	}

	if (!CharacterMesh->DoesSocketExist(ArmorData->EquippedSocketName))
	{
		UE_LOG(LogTemp, Warning, TEXT("Armor visual attach skipped for %s: socket %s does not exist on mesh %s."),
			*GetNameSafe(ArmorData),
			*ArmorData->EquippedSocketName.ToString(),
			*GetNameSafe(CharacterMesh->GetSkeletalMeshAsset()));
		ClearArmorVisual(ArmorVisualComponent);
		return;
	}

	if (!IsValid(ArmorVisualComponent))
	{
		ArmorVisualComponent = NewObject<UStaticMeshComponent>(GetOwner(), ComponentName);
		ArmorVisualComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		ArmorVisualComponent->SetGenerateOverlapEvents(false);
		ArmorVisualComponent->SetVisibility(false);
		ArmorVisualComponent->RegisterComponent();
	}

	ArmorVisualComponent->SetStaticMesh(ArmorData->WorldMesh);
	ArmorVisualComponent->AttachToComponent(CharacterMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, ArmorData->EquippedSocketName);
	ArmorVisualComponent->SetRelativeTransform(ArmorData->EquippedRelativeTransform);
	ArmorVisualComponent->SetVisibility(true);
}

void UProtoEquipmentComponent::ClearArmorVisual(UStaticMeshComponent* ArmorVisualComponent)
{
	if (!IsValid(ArmorVisualComponent))
	{
		return;
	}

	ArmorVisualComponent->SetStaticMesh(nullptr);
	ArmorVisualComponent->SetVisibility(false);
}

void UProtoEquipmentComponent::RefreshArmorAttributes()
{
	if (!IsValid(OwningCharacter))
	{
		return;
	}

	SyncEquippedArmorConditionsFromInventory();

	UProtoAttributeSet* AttributeSet = OwningCharacter->GetAttributeSet();
	if (!IsValid(AttributeSet))
	{
		return;
	}

	float DamageResistance = 0.f;
	float DamageThreshold = 0.f;
	GetEquippedArmorDefenseStats(DamageResistance, DamageThreshold);

	if (const AProtoPlayerState* ProtoPlayerState = OwningCharacter->GetPlayerState<AProtoPlayerState>())
	{
		const UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent();
		DamageThreshold += IsValid(PerkComponent) ? PerkComponent->GetDamageThresholdGranted() : 0.f;
	}

	AttributeSet->SetDamageResistance(DamageResistance);
	AttributeSet->SetDamageThreshold(DamageThreshold);

	UE_LOG(LogTemp, Log, TEXT("Armor attributes refreshed: Character=%s DR=%.2f DT=%.2f."),
		*GetNameSafe(OwningCharacter),
		AttributeSet->GetDamageResistance(),
		AttributeSet->GetDamageThreshold());
}

void UProtoEquipmentComponent::SyncEquippedArmorConditionsFromInventory()
{
	UProtoInventoryComponent* CharacterInventory = IsValid(OwningCharacter) ? OwningCharacter->GetInventoryComponent() : nullptr;
	if (!IsValid(CharacterInventory))
	{
		return;
	}

	auto SyncArmorCondition = [CharacterInventory](UProtoArmorData* ArmorData, float& ArmorCondition)
	{
		if (!IsValid(ArmorData) || ArmorData->MaxCondition <= 0.f)
		{
			return;
		}

		FProtoInventoryEntry InventoryEntry;
		if (CharacterInventory->GetInventoryEntry(ArmorData, InventoryEntry))
		{
			ArmorCondition = FMath::Clamp(InventoryEntry.Condition, 0.f, ArmorData->MaxCondition);
		}
		else if (ArmorCondition < 0.f)
		{
			ArmorCondition = FMath::Clamp(ArmorData->StartingCondition, 0.f, ArmorData->MaxCondition);
		}
	};

	if (IsValid(EquippedFullBodyArmorData))
	{
		SyncArmorCondition(EquippedFullBodyArmorData, EquippedFullBodyArmorCondition);
	}
	else
	{
		SyncArmorCondition(EquippedBodyArmorData, EquippedBodyArmorCondition);
		SyncArmorCondition(EquippedHeadwearData, EquippedHeadwearCondition);
	}
}

float UProtoEquipmentComponent::GetArmorDamageResistanceMultiplier(const UProtoArmorData* ArmorData, float ArmorCondition) const
{
	if (!IsValid(ArmorData) || ArmorData->MaxCondition <= 0.f)
	{
		return 1.f;
	}

	const float ConditionPercent = FMath::Clamp(ArmorCondition / ArmorData->MaxCondition, 0.f, 1.f);
	if (ConditionPercent >= 0.5f)
	{
		return 1.f;
	}

	return ConditionPercent / 0.5f;
}

float UProtoEquipmentComponent::GetArmorDamageThresholdMultiplier(const UProtoArmorData* ArmorData, float ArmorCondition) const
{
	if (!IsValid(ArmorData) || ArmorData->MaxCondition <= 0.f)
	{
		return 1.f;
	}

	const float ConditionPercent = FMath::Clamp(ArmorCondition / ArmorData->MaxCondition, 0.f, 1.f);
	return ConditionPercent <= 0.f ? 0.f : 1.f;
}

bool UProtoEquipmentComponent::DamageArmorCondition(UProtoArmorData* ArmorData, float& ArmorCondition, float IncomingDamage)
{
	if (!IsValid(ArmorData) || ArmorData->MaxCondition <= 0.f || ArmorData->ConditionLossPerDamagePoint <= 0.f || IncomingDamage <= 0.f)
	{
		return false;
	}

	if (ArmorCondition < 0.f)
	{
		ArmorCondition = FMath::Clamp(ArmorData->StartingCondition, 0.f, ArmorData->MaxCondition);
	}

	if (ArmorCondition <= 0.f)
	{
		return false;
	}

	const float ConditionLoss = IncomingDamage * ArmorData->ConditionLossPerDamagePoint;
	ArmorCondition = FMath::Clamp(ArmorCondition - ConditionLoss, 0.f, ArmorData->MaxCondition);

	if (IsValid(OwningCharacter))
	{
		if (UProtoInventoryComponent* CharacterInventory = OwningCharacter->GetInventoryComponent())
		{
			CharacterInventory->SetItemCondition(ArmorData, ArmorCondition);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Armor condition damaged: Armor=%s Condition=%.2f/%.2f Loss=%.2f."),
		*GetNameSafe(ArmorData),
		ArmorCondition,
		ArmorData->MaxCondition,
		ConditionLoss);

	return true;
}
