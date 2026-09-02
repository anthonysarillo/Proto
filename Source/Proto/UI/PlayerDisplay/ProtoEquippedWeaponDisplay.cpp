// Sarillo Creative Co.

#include "UI/PlayerDisplay/ProtoEquippedWeaponDisplay.h"

#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/Border.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Data/Items/ProtoWeaponData.h"

void UProtoEquippedWeaponDisplay::NativeConstruct()
{
	Super::NativeConstruct();

	SetVisibility(ESlateVisibility::HitTestInvisible);
	RefreshBorderVisibility();
	RefreshEquippedWeaponDisplay();
}

void UProtoEquippedWeaponDisplay::NativeDestruct()
{
	UnbindEquipmentDelegates();

	Super::NativeDestruct();
}

void UProtoEquippedWeaponDisplay::SetOwningProtoPlayer(AProtoPlayer* NewOwningProtoPlayer)
{
	if (OwningProtoPlayer == NewOwningProtoPlayer)
	{
		RefreshEquippedWeaponDisplay();
		return;
	}

	UnbindEquipmentDelegates();
	OwningProtoPlayer = NewOwningProtoPlayer;
	BindEquipmentDelegates();
	RefreshEquippedWeaponDisplay();
}

void UProtoEquippedWeaponDisplay::RefreshEquippedWeaponDisplay()
{
	if (bHiddenForConversation)
	{
		CollapseWeaponDisplayWidgets();
		SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	UProtoWeaponData* EquippedWeaponData = nullptr;
	int32 ClipAmmo = 0;
	int32 ReserveAmmo = 0;
	int32 ThrowableQuantity = 0;
	float Condition = -1.f;
	float MaxCondition = 0.f;
	const bool bShouldShowWeaponInfo = IsValid(OwningProtoPlayer) && OwningProtoPlayer->IsCombatReady();

	if (bShouldShowWeaponInfo)
	{
		if (UProtoEquipmentComponent* EquipmentComponent = OwningProtoPlayer->GetEquipmentComponent())
		{
			EquippedWeaponData = EquipmentComponent->GetEquippedWeaponData();
			ClipAmmo = EquipmentComponent->GetEquippedWeaponClipAmmo();
			ReserveAmmo = EquipmentComponent->GetEquippedWeaponReserveAmmo();
			Condition = EquipmentComponent->GetEquippedWeaponCondition();
			MaxCondition = EquipmentComponent->GetEquippedWeaponMaxCondition();
		}

		if (UProtoInventoryComponent* InventoryComponent = OwningProtoPlayer->GetInventoryComponent())
		{
			ThrowableQuantity = IsValid(EquippedWeaponData) ? InventoryComponent->CountItem(EquippedWeaponData) : 0;
		}
	}

	if (IsValid(EquippedWeaponNameText))
	{
		EquippedWeaponNameText->SetText(bShouldShowWeaponInfo && IsValid(EquippedWeaponData)
			? EquippedWeaponData->DisplayName
			: FText::GetEmpty());
		EquippedWeaponNameText->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	if (IsValid(EquippedWeaponAmmoText))
	{
		if (bShouldShowWeaponInfo && IsValid(EquippedWeaponData) && EquippedWeaponData->UsesAmmo())
		{
			EquippedWeaponAmmoText->SetText(FText::Format(
				NSLOCTEXT("ProtoEquippedWeaponDisplay", "AmmoFormat", "{0} / {1}"),
				FText::AsNumber(ClipAmmo),
				FText::AsNumber(ReserveAmmo)));
			EquippedWeaponAmmoText->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		else if (bShouldShowWeaponInfo
			&& IsValid(EquippedWeaponData)
			&& EquippedWeaponData->WeaponItemType == EProtoWeaponItemType::Explosive
			&& EquippedWeaponData->ExplosiveWeaponItemType == EProtoExplosiveWeaponItemType::Thrown)
		{
			EquippedWeaponAmmoText->SetText(FText::Format(
				NSLOCTEXT("ProtoEquippedWeaponDisplay", "ThrowableQuantityFormat", "x{0}"),
				FText::AsNumber(ThrowableQuantity)));
			EquippedWeaponAmmoText->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		else
		{
			EquippedWeaponAmmoText->SetText(FText::GetEmpty());
			EquippedWeaponAmmoText->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
	}

	if (IsValid(EquippedWeaponDurabilityBar))
	{
		const bool bShowDurability = bShouldShowWeaponInfo && MaxCondition > 0.f;
		EquippedWeaponDurabilityBar->SetPercent(bShowDurability ? FMath::Clamp(Condition / MaxCondition, 0.f, 1.f) : 0.f);
		EquippedWeaponDurabilityBar->SetVisibility(bShowDurability ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}

	RefreshBorderVisibility();
}

void UProtoEquippedWeaponDisplay::SetHiddenForConversation(bool bNewHiddenForConversation)
{
	bHiddenForConversation = bNewHiddenForConversation;
	RefreshEquippedWeaponDisplay();
}

void UProtoEquippedWeaponDisplay::HandleEquippedWeaponChanged(UProtoWeaponData* EquippedWeaponData)
{
	RefreshEquippedWeaponDisplay();
}

void UProtoEquippedWeaponDisplay::HandleCombatReadyChanged(bool bNewCombatReady)
{
	RefreshEquippedWeaponDisplay();
}

void UProtoEquippedWeaponDisplay::HandleInventoryChanged()
{
	RefreshEquippedWeaponDisplay();
}

void UProtoEquippedWeaponDisplay::HandleWeaponAmmoChanged(UProtoWeaponData* EquippedWeaponData, int32 ClipAmmo, int32 ReserveAmmo)
{
	RefreshEquippedWeaponDisplay();
}

void UProtoEquippedWeaponDisplay::HandleWeaponConditionChanged(UProtoWeaponData* EquippedWeaponData, float Condition, float MaxCondition)
{
	RefreshEquippedWeaponDisplay();
}

void UProtoEquippedWeaponDisplay::BindEquipmentDelegates()
{
	BoundEquipmentComponent = IsValid(OwningProtoPlayer) ? OwningProtoPlayer->GetEquipmentComponent() : nullptr;
	if (!IsValid(BoundEquipmentComponent))
	{
		return;
	}

	BoundEquipmentComponent->OnEquippedWeaponChanged.AddUniqueDynamic(this, &ThisClass::HandleEquippedWeaponChanged);
	BoundEquipmentComponent->OnWeaponAmmoChanged.AddUniqueDynamic(this, &ThisClass::HandleWeaponAmmoChanged);
	BoundEquipmentComponent->OnWeaponConditionChanged.AddUniqueDynamic(this, &ThisClass::HandleWeaponConditionChanged);

	OwningProtoPlayer->OnCombatReadyChanged.AddUniqueDynamic(this, &ThisClass::HandleCombatReadyChanged);

	BoundInventoryComponent = OwningProtoPlayer->GetInventoryComponent();
	if (IsValid(BoundInventoryComponent))
	{
		BoundInventoryComponent->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleInventoryChanged);
	}
}

void UProtoEquippedWeaponDisplay::UnbindEquipmentDelegates()
{
	if (IsValid(BoundEquipmentComponent))
	{
		BoundEquipmentComponent->OnEquippedWeaponChanged.RemoveDynamic(this, &ThisClass::HandleEquippedWeaponChanged);
		BoundEquipmentComponent->OnWeaponAmmoChanged.RemoveDynamic(this, &ThisClass::HandleWeaponAmmoChanged);
		BoundEquipmentComponent->OnWeaponConditionChanged.RemoveDynamic(this, &ThisClass::HandleWeaponConditionChanged);
		BoundEquipmentComponent = nullptr;
	}

	if (IsValid(OwningProtoPlayer))
	{
		OwningProtoPlayer->OnCombatReadyChanged.RemoveDynamic(this, &ThisClass::HandleCombatReadyChanged);
	}

	if (IsValid(BoundInventoryComponent))
	{
		BoundInventoryComponent->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleInventoryChanged);
		BoundInventoryComponent = nullptr;
	}
}

void UProtoEquippedWeaponDisplay::RefreshBorderVisibility()
{
	if (bHiddenForConversation)
	{
		CollapseWeaponDisplayWidgets();
		SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	SetVisibility(ESlateVisibility::HitTestInvisible);

	if (IsValid(EquippedWeaponDurabilityBorder))
	{
		EquippedWeaponDurabilityBorder->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	if (IsValid(EquippedWeaponNameBorder))
	{
		EquippedWeaponNameBorder->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	if (IsValid(EquippedWeaponAmmoBorder))
	{
		EquippedWeaponAmmoBorder->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
}

void UProtoEquippedWeaponDisplay::CollapseWeaponDisplayWidgets()
{
	if (IsValid(EquippedWeaponDurabilityBorder))
	{
		EquippedWeaponDurabilityBorder->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(EquippedWeaponNameBorder))
	{
		EquippedWeaponNameBorder->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(EquippedWeaponAmmoBorder))
	{
		EquippedWeaponAmmoBorder->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(EquippedWeaponDurabilityBar))
	{
		EquippedWeaponDurabilityBar->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(EquippedWeaponNameText))
	{
		EquippedWeaponNameText->SetText(FText::GetEmpty());
		EquippedWeaponNameText->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (IsValid(EquippedWeaponAmmoText))
	{
		EquippedWeaponAmmoText->SetText(FText::GetEmpty());
		EquippedWeaponAmmoText->SetVisibility(ESlateVisibility::Collapsed);
	}
}
