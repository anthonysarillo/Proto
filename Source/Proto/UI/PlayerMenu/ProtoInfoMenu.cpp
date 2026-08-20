// Sarillo Creative Co.


#include "UI/PlayerMenu/ProtoInfoMenu.h"

#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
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
}

void UProtoInfoMenu::SetQuestComponent(UProtoQuestComponent* NewQuestComponent)
{
	if (IsValid(QuestsMenu))
	{
		QuestsMenu->SetQuestComponent(NewQuestComponent);
	}
}

void UProtoInfoMenu::ShowMapMenu()
{
	if (IsValid(InfoMenuSwitcher) && IsValid(MapMenu))
	{
		InfoMenuSwitcher->SetActiveWidget(MapMenu);
	}
}

void UProtoInfoMenu::ShowQuestsMenu()
{
	if (IsValid(InfoMenuSwitcher) && IsValid(QuestsMenu))
	{
		QuestsMenu->RefreshQuests();
		InfoMenuSwitcher->SetActiveWidget(QuestsMenu);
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
