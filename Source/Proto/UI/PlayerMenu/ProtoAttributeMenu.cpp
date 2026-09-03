// Sarillo Creative Co.

#include "UI/PlayerMenu/ProtoAttributeMenu.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoChallengesMenu.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoConditionMenu.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoHumanMenu.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoPerksMenu.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoTalentsMenu.h"

void UProtoAttributeMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(ConditionButton))
	{
		ConditionButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConditionButtonClicked);
	}
	if (IsValid(HumanButton))
	{
		HumanButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHumanButtonClicked);
	}
	if (IsValid(TalentsButton))
	{
		TalentsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleTalentsButtonClicked);
	}
	if (IsValid(PerksButton))
	{
		PerksButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePerksButtonClicked);
	}
	if (IsValid(ChallengesButton))
	{
		ChallengesButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleChallengesButtonClicked);
	}

	if (IsValid(TalentsMenu))
	{
		TalentsMenu->OnTalentChangesAccepted.AddUniqueDynamic(this, &ThisClass::HandleTalentChangesAccepted);
	}

	if (IsValid(PerksMenu))
	{
		PerksMenu->OnHumanAttributePointGranted.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributePointGranted);
	}
}

void UProtoAttributeMenu::SetProtoPlayerState(AProtoPlayerState* NewPlayerState)
{
	PlayerState = NewPlayerState;
	RefreshConditionBinding();
	RefreshHumanBinding();
	RefreshTalentBinding();
	RefreshPerkBinding();
	RefreshChallengeBinding();
}

void UProtoAttributeMenu::ShowLastOpenedMenu()
{
	if (!bHasOpenedAttributeMenuPage)
	{
		ShowAttributePage(EProtoAttributeMenuPage::Condition);
		return;
	}

	ShowAttributePage(LastOpenedPage);
}

void UProtoAttributeMenu::ShowTalentsMenu()
{
	ShowAttributePage(EProtoAttributeMenuPage::Talents);
}

void UProtoAttributeMenu::ShowHumanMenu()
{
	ShowAttributePage(EProtoAttributeMenuPage::Human);
}

void UProtoAttributeMenu::ShowPerksMenu()
{
	ShowAttributePage(EProtoAttributeMenuPage::Perks);
}

void UProtoAttributeMenu::HandleConditionButtonClicked()
{
	ShowAttributePage(EProtoAttributeMenuPage::Condition);
}

void UProtoAttributeMenu::HandleHumanButtonClicked()
{
	ShowAttributePage(EProtoAttributeMenuPage::Human);
}

void UProtoAttributeMenu::HandleTalentsButtonClicked()
{
	ShowAttributePage(EProtoAttributeMenuPage::Talents);
}

void UProtoAttributeMenu::HandlePerksButtonClicked()
{
	ShowAttributePage(EProtoAttributeMenuPage::Perks);
}

void UProtoAttributeMenu::HandleChallengesButtonClicked()
{
	ShowAttributePage(EProtoAttributeMenuPage::Challenges);
}

void UProtoAttributeMenu::HandleTalentChangesAccepted()
{
	ShowPerksMenu();
}

void UProtoAttributeMenu::HandleHumanAttributePointGranted()
{
	ShowHumanMenu();
}

void UProtoAttributeMenu::ShowAttributePage(EProtoAttributeMenuPage NewPage)
{
	LastOpenedPage = NewPage;
	bHasOpenedAttributeMenuPage = true;

	UWidget* PageWidget = GetPageWidget(NewPage);
	if (IsValid(AttributeMenuSwitcher) && IsValid(PageWidget))
	{
		AttributeMenuSwitcher->SetActiveWidget(PageWidget);
	}

	RefreshConditionBinding();
	RefreshHumanBinding();
	RefreshTalentBinding();
	RefreshPerkBinding();
	RefreshChallengeBinding();
}

UWidget* UProtoAttributeMenu::GetPageWidget(EProtoAttributeMenuPage Page) const
{
	switch (Page)
	{
	case EProtoAttributeMenuPage::Condition:
		return ConditionMenu;
	case EProtoAttributeMenuPage::Human:
		return HumanMenu;
	case EProtoAttributeMenuPage::Talents:
		return TalentsMenu;
	case EProtoAttributeMenuPage::Perks:
		return PerksMenu;
	case EProtoAttributeMenuPage::Challenges:
		return ChallengesMenu;
	default:
		return ConditionMenu;
	}
}

void UProtoAttributeMenu::RefreshConditionBinding()
{
	if (IsValid(ConditionMenu))
	{
		ConditionMenu->SetConditionComponent(IsValid(PlayerState) ? PlayerState->GetConditionComponent() : nullptr);
		ConditionMenu->SetActiveEffectComponent(IsValid(PlayerState) ? PlayerState->GetActiveEffectComponent() : nullptr);

		AProtoCharacter* ProtoCharacter = IsValid(PlayerState) ? Cast<AProtoCharacter>(PlayerState->GetPawn()) : nullptr;
		ConditionMenu->SetAbilitySystemComponent(IsValid(ProtoCharacter) ? ProtoCharacter->GetAbilitySystemComponent() : nullptr);
		ConditionMenu->SetInventoryComponent(IsValid(ProtoCharacter) ? ProtoCharacter->GetInventoryComponent() : nullptr);
		ConditionMenu->SetObservedCharacter(ProtoCharacter);
	}
}

void UProtoAttributeMenu::RefreshHumanBinding()
{
	if (IsValid(HumanMenu))
	{
		HumanMenu->SetHumanComponent(IsValid(PlayerState) ? PlayerState->GetHumanComponent() : nullptr);
		HumanMenu->SetPerkComponent(IsValid(PlayerState) ? PlayerState->GetPerkComponent() : nullptr);
	}
}

void UProtoAttributeMenu::RefreshTalentBinding()
{
	if (IsValid(TalentsMenu))
	{
		TalentsMenu->SetTalentComponent(IsValid(PlayerState) ? PlayerState->GetTalentComponent() : nullptr);
	}
}

void UProtoAttributeMenu::RefreshPerkBinding()
{
	if (IsValid(PerksMenu))
	{
		PerksMenu->SetPerkComponent(IsValid(PlayerState) ? PlayerState->GetPerkComponent() : nullptr);
	}
}

void UProtoAttributeMenu::RefreshChallengeBinding()
{
	if (IsValid(ChallengesMenu))
	{
		ChallengesMenu->SetChallengeComponent(IsValid(PlayerState) ? PlayerState->GetChallengeComponent() : nullptr);
	}
}
