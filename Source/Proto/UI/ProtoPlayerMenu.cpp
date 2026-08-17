// Sarillo Creative Co.

#include "UI/ProtoPlayerMenu.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "UI/PlayerMenu/ProtoInventoryMenu.h"
#include "UI/PlayerMenu/ProtoStatHeader.h"

void UProtoPlayerMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(InventoryButton))
	{
		InventoryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleInventoryButtonClicked);
	}
}

void UProtoPlayerMenu::NativeDestruct()
{
	BindInventoryComponent(nullptr);
	BindEquipmentComponent(nullptr);
	Super::NativeDestruct();
}

void UProtoPlayerMenu::SetOwningProtoCharacter(AProtoCharacter* NewOwningCharacter)
{
	OwningCharacter = NewOwningCharacter;
	BindInventoryComponent(IsValid(OwningCharacter) ? OwningCharacter->GetInventoryComponent() : nullptr);
	BindEquipmentComponent(IsValid(OwningCharacter) ? OwningCharacter->GetEquipmentComponent() : nullptr);

	if (IsValid(InventoryMenu))
	{
		InventoryMenu->SetInventoryComponent(InventoryComponent);
		InventoryMenu->SetEquipmentComponent(EquipmentComponent);
	}

	RefreshStatHeader();
	ShowInventoryMenu();
}

void UProtoPlayerMenu::ShowInventoryMenu()
{
	if (IsValid(PlayerMenuSwitcher) && IsValid(InventoryMenu))
	{
		InventoryMenu->ResetSelectedItemToEquipped();
		PlayerMenuSwitcher->SetActiveWidget(InventoryMenu);
	}
}

void UProtoPlayerMenu::HandleInventoryButtonClicked()
{
	ShowInventoryMenu();
}

void UProtoPlayerMenu::HandleBackpackChanged(float Backpack, float BackpackMax)
{
	if (IsValid(StatHeader))
	{
		StatHeader->SetBackpackStats(Backpack, BackpackMax);
	}
}

void UProtoPlayerMenu::BindInventoryComponent(UProtoInventoryComponent* NewInventoryComponent)
{
	if (InventoryComponent == NewInventoryComponent)
	{
		return;
	}

	if (IsValid(InventoryComponent))
	{
		InventoryComponent->OnBackpackChanged.RemoveDynamic(this, &ThisClass::HandleBackpackChanged);
		InventoryComponent->OnCurrencyChanged.RemoveDynamic(this, &ThisClass::HandleCurrencyChanged);
	}

	InventoryComponent = NewInventoryComponent;

	if (IsValid(InventoryComponent))
	{
		InventoryComponent->OnBackpackChanged.AddUniqueDynamic(this, &ThisClass::HandleBackpackChanged);
		InventoryComponent->OnCurrencyChanged.AddUniqueDynamic(this, &ThisClass::HandleCurrencyChanged);
	}
}

void UProtoPlayerMenu::HandleCurrencyChanged(int32 Currency)
{
	if (IsValid(StatHeader))
	{
		StatHeader->SetCurrency(Currency);
	}
}

void UProtoPlayerMenu::BindEquipmentComponent(UProtoEquipmentComponent* NewEquipmentComponent)
{
	EquipmentComponent = NewEquipmentComponent;
}

void UProtoPlayerMenu::RefreshStatHeader()
{
	if (IsValid(InventoryComponent))
	{
		HandleBackpackChanged(InventoryComponent->GetBackpack(), InventoryComponent->GetBackpackMax());
		HandleCurrencyChanged(InventoryComponent->GetCurrency());
	}
	else if (IsValid(StatHeader))
	{
		StatHeader->SetBackpackStats(0.f, 0.f);
		StatHeader->SetCurrency(0);
	}
}
