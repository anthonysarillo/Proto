// Sarillo Creative Co.

#include "UI/ProtoPlayerMenu.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Components/ProtoLocationComponent.h"
#include "Characters/Player/Components/ProtoHonorComponent.h"
#include "Characters/Player/Components/ProtoRespectComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/Widget.h"
#include "Components/WidgetSwitcher.h"
#include "UI/PlayerMenu/ProtoAttributeMenu.h"
#include "UI/PlayerMenu/ProtoInfoMenu.h"
#include "UI/PlayerMenu/ProtoInventoryMenu.h"
#include "UI/PlayerMenu/ProtoStatHeader.h"

void UProtoPlayerMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	DisableButtonKeyboardFocus();

	if (IsValid(AttributeButton))
	{
		AttributeButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAttributeButtonClicked);
	}

	if (IsValid(InventoryButton))
	{
		InventoryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleInventoryButtonClicked);
	}

	if (IsValid(InfoButton))
	{
		InfoButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleInfoButtonClicked);
	}
}

void UProtoPlayerMenu::DisableButtonKeyboardFocus() const
{
	if (!IsValid(WidgetTree))
	{
		return;
	}

	WidgetTree->ForEachWidget([](UWidget* Widget)
	{
		if (UButton* Button = Cast<UButton>(Widget))
		{
			Button->IsFocusable = false;
		}
	});
}

void UProtoPlayerMenu::NativeDestruct()
{
	BindInventoryComponent(nullptr);
	BindEquipmentComponent(nullptr);
	BindQuestComponent(nullptr);
	BindLocationComponent(nullptr);
	Super::NativeDestruct();
}

void UProtoPlayerMenu::SetOwningProtoCharacter(AProtoCharacter* NewOwningCharacter)
{
	OwningCharacter = NewOwningCharacter;
	BindInventoryComponent(IsValid(OwningCharacter) ? OwningCharacter->GetInventoryComponent() : nullptr);
	BindEquipmentComponent(IsValid(OwningCharacter) ? OwningCharacter->GetEquipmentComponent() : nullptr);
	AProtoPlayer* OwningPlayer = Cast<AProtoPlayer>(OwningCharacter);
	BindQuestComponent(IsValid(OwningPlayer) ? OwningPlayer->GetQuestComponent() : nullptr);
	BindLocationComponent(IsValid(OwningPlayer) ? OwningPlayer->GetLocationComponent() : nullptr);

	if (IsValid(InventoryMenu))
	{
		InventoryMenu->SetInventoryComponent(InventoryComponent);
		InventoryMenu->SetEquipmentComponent(EquipmentComponent);
	}

	if (IsValid(AttributeMenu))
	{
		AttributeMenu->SetProtoPlayerState(IsValid(OwningCharacter) ? OwningCharacter->GetPlayerState<AProtoPlayerState>() : nullptr);
	}

	if (IsValid(InfoMenu))
	{
		InfoMenu->SetQuestComponent(QuestComponent);
		InfoMenu->SetLocationComponent(LocationComponent);
		AProtoPlayerState* ProtoPlayerState = IsValid(OwningCharacter) ? OwningCharacter->GetPlayerState<AProtoPlayerState>() : nullptr;
		InfoMenu->SetHonorComponent(IsValid(ProtoPlayerState) ? ProtoPlayerState->GetHonorComponent() : nullptr);
		InfoMenu->SetRespectComponent(IsValid(ProtoPlayerState) ? ProtoPlayerState->GetRespectComponent() : nullptr);
	}

	if (IsValid(StatHeader))
	{
		StatHeader->SetOwningProtoCharacter(OwningCharacter);
	}

	RefreshStatHeader();
	if (!bHasOpenedPlayerMenuPage)
	{
		ShowAttributeMenu();
	}
	else
	{
		switch (LastOpenedPage)
		{
		case EProtoPlayerMenuPage::Attribute:
			ShowAttributeMenu();
			break;
		case EProtoPlayerMenuPage::Inventory:
			ShowInventoryMenu();
			break;
		case EProtoPlayerMenuPage::Info:
			ShowInfoMenu();
			break;
		default:
			ShowAttributeMenu();
			break;
		}
	}
}

void UProtoPlayerMenu::ShowAttributeMenu()
{
	LastOpenedPage = EProtoPlayerMenuPage::Attribute;
	bHasOpenedPlayerMenuPage = true;

	if (IsValid(PlayerMenuSwitcher) && IsValid(AttributeMenu))
	{
		AttributeMenu->ShowLastOpenedMenu();
		PlayerMenuSwitcher->SetActiveWidget(AttributeMenu);
	}

	if (IsValid(StatHeader))
	{
		StatHeader->SetHeaderMode(EProtoStatHeaderMode::Attribute);
	}
}

void UProtoPlayerMenu::ShowInventoryMenu()
{
	LastOpenedPage = EProtoPlayerMenuPage::Inventory;
	bHasOpenedPlayerMenuPage = true;

	if (IsValid(PlayerMenuSwitcher) && IsValid(InventoryMenu))
	{
		InventoryMenu->ResetSelectedItemToEquipped();
		PlayerMenuSwitcher->SetActiveWidget(InventoryMenu);
	}

	if (IsValid(StatHeader))
	{
		StatHeader->SetHeaderMode(EProtoStatHeaderMode::Inventory);
	}
}

void UProtoPlayerMenu::ShowInfoMenu()
{
	LastOpenedPage = EProtoPlayerMenuPage::Info;
	bHasOpenedPlayerMenuPage = true;

	if (IsValid(PlayerMenuSwitcher) && IsValid(InfoMenu))
	{
		InfoMenu->ShowLastOpenedMenu();
		PlayerMenuSwitcher->SetActiveWidget(InfoMenu);
	}

	if (IsValid(StatHeader))
	{
		StatHeader->SetHeaderMode(EProtoStatHeaderMode::Info);
	}
}

void UProtoPlayerMenu::ShowAttributeTalentsMenu()
{
	ShowAttributeMenu();
	if (IsValid(AttributeMenu))
	{
		AttributeMenu->ShowTalentsMenu();
	}
}

void UProtoPlayerMenu::ShowAttributePerksMenu()
{
	ShowAttributeMenu();
	if (IsValid(AttributeMenu))
	{
		AttributeMenu->ShowPerksMenu();
	}
}

void UProtoPlayerMenu::HandleAttributeButtonClicked()
{
	ShowAttributeMenu();
}

void UProtoPlayerMenu::HandleInventoryButtonClicked()
{
	ShowInventoryMenu();
}

void UProtoPlayerMenu::HandleInfoButtonClicked()
{
	ShowInfoMenu();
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

void UProtoPlayerMenu::BindQuestComponent(UProtoQuestComponent* NewQuestComponent)
{
	QuestComponent = NewQuestComponent;
}

void UProtoPlayerMenu::BindLocationComponent(UProtoLocationComponent* NewLocationComponent)
{
	LocationComponent = NewLocationComponent;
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
