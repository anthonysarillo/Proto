// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoHumanAttributeEntry.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UProtoHumanAttributeEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(EntryButton))
	{
		EntryButton->IsFocusable = false;
		EntryButton->OnHovered.AddUniqueDynamic(this, &ThisClass::HandleEntryHovered);
	}

	if (IsValid(PlusButton))
	{
		PlusButton->IsFocusable = false;
		PlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePlusClicked);
	}
}

void UProtoHumanAttributeEntry::SetHumanAttribute(EProtoHumanAttribute NewHumanAttribute, const FText& DisplayName, int32 EffectiveValue, int32 Modifier, bool bCanIncrease)
{
	HumanAttribute = NewHumanAttribute;

	if (IsValid(AttributeNameText))
	{
		AttributeNameText->SetText(DisplayName);
	}

	if (IsValid(AttributeValueText))
	{
		AttributeValueText->SetText(FText::AsNumber(EffectiveValue));
	}

	if (IsValid(AttributeModifierText))
	{
		if (Modifier == 0)
		{
			AttributeModifierText->SetText(FText::GetEmpty());
			AttributeModifierText->SetVisibility(ESlateVisibility::Collapsed);
		}
		else
		{
			AttributeModifierText->SetText(FText::Format(
				NSLOCTEXT("ProtoHumanAttributeEntry", "ModifierFormat", "{0}{1}"),
				FText::FromString(Modifier > 0 ? TEXT("+") : TEXT("")),
				FText::AsNumber(Modifier)));
			AttributeModifierText->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		}
	}

	if (IsValid(PlusButton))
	{
		PlusButton->SetVisibility(bCanIncrease ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
		PlusButton->SetIsEnabled(bCanIncrease && EffectiveValue < 10);
	}
}

void UProtoHumanAttributeEntry::HandleEntryHovered()
{
	OnEntryHovered.Broadcast(HumanAttribute);
}

void UProtoHumanAttributeEntry::HandlePlusClicked()
{
	OnPlusClicked.Broadcast(HumanAttribute);
}
