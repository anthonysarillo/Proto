// Sarillo Creative Co.


#include "UI/PlayerMenu/ProtoInfoMenu.h"

#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "UI/PlayerMenu/InfoMenu/ProtoHonorMenu.h"
#include "UI/PlayerMenu/InfoMenu/ProtoMapMenu.h"
#include "UI/PlayerMenu/InfoMenu/ProtoQuestsMenu.h"

void UProtoInfoMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(MapButton))
	{
		MapButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMapButtonClicked);
	}

	if (IsValid(QuestsButton))
	{
		QuestsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleQuestsButtonClicked);
	}

	if (IsValid(HonorButton))
	{
		HonorButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHonorButtonClicked);
	}
}

void UProtoInfoMenu::SetQuestComponent(UProtoQuestComponent* NewQuestComponent)
{
	if (IsValid(QuestsMenu))
	{
		QuestsMenu->SetQuestComponent(NewQuestComponent);
	}
}

void UProtoInfoMenu::SetLocationComponent(UProtoLocationComponent* NewLocationComponent)
{
	if (IsValid(MapMenu))
	{
		MapMenu->SetLocationComponent(NewLocationComponent);
	}
}

void UProtoInfoMenu::SetHonorComponent(UProtoHonorComponent* NewHonorComponent)
{
	if (IsValid(HonorMenu))
	{
		HonorMenu->SetHonorComponent(NewHonorComponent);
	}
}

void UProtoInfoMenu::ShowMapMenu()
{
	LastOpenedPage = EProtoInfoMenuPage::Map;
	bHasOpenedInfoMenuPage = true;

	if (IsValid(InfoMenuSwitcher) && IsValid(MapMenu))
	{
		MapMenu->RefreshLocations();
		InfoMenuSwitcher->SetActiveWidget(MapMenu);
	}
}

void UProtoInfoMenu::ShowQuestsMenu()
{
	LastOpenedPage = EProtoInfoMenuPage::Quests;
	bHasOpenedInfoMenuPage = true;

	if (IsValid(InfoMenuSwitcher) && IsValid(QuestsMenu))
	{
		QuestsMenu->RefreshQuests();
		InfoMenuSwitcher->SetActiveWidget(QuestsMenu);
	}
}

void UProtoInfoMenu::ShowHonorMenu()
{
	LastOpenedPage = EProtoInfoMenuPage::Honor;
	bHasOpenedInfoMenuPage = true;

	if (IsValid(InfoMenuSwitcher) && IsValid(HonorMenu))
	{
		HonorMenu->RefreshHonor();
		InfoMenuSwitcher->SetActiveWidget(HonorMenu);
	}
}

void UProtoInfoMenu::ShowLastOpenedMenu()
{
	if (!bHasOpenedInfoMenuPage)
	{
		ShowMapMenu();
		return;
	}

	switch (LastOpenedPage)
	{
	case EProtoInfoMenuPage::Map:
		ShowMapMenu();
		break;
	case EProtoInfoMenuPage::Quests:
		ShowQuestsMenu();
		break;
	case EProtoInfoMenuPage::Honor:
		ShowHonorMenu();
		break;
	default:
		ShowMapMenu();
		break;
	}
}

void UProtoInfoMenu::HandleMapButtonClicked()
{
	ShowMapMenu();
}

void UProtoInfoMenu::HandleQuestsButtonClicked()
{
	ShowQuestsMenu();
}

void UProtoInfoMenu::HandleHonorButtonClicked()
{
	ShowHonorMenu();
}
