// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoBodyConditionMenu.h"

#include "Characters/ProtoCharacter.h"
#include "Components/TextBlock.h"

void UProtoBodyConditionMenu::NativeConstruct()
{
	Super::NativeConstruct();

	RefreshBodyPartValues();
}

void UProtoBodyConditionMenu::SetObservedCharacter(AProtoCharacter* NewObservedCharacter)
{
	if (ObservedCharacter == NewObservedCharacter)
	{
		return;
	}

	ObservedCharacter = NewObservedCharacter;
	RefreshBodyPartValues();
}

void UProtoBodyConditionMenu::RefreshBodyPartValues()
{
	SetBodyPartDisplay(HeadConditionText, EProtoBodyPart::Head);
	SetBodyPartDisplay(TorsoConditionText, EProtoBodyPart::Torso);
	SetBodyPartDisplay(LeftArmConditionText, EProtoBodyPart::LeftArm);
	SetBodyPartDisplay(RightArmConditionText, EProtoBodyPart::RightArm);
	SetBodyPartDisplay(LeftLegConditionText, EProtoBodyPart::LeftLeg);
	SetBodyPartDisplay(RightLegConditionText, EProtoBodyPart::RightLeg);
}

void UProtoBodyConditionMenu::SetBodyPartDisplay(UTextBlock* ValueText, EProtoBodyPart BodyPart) const
{
	if (!IsValid(ValueText))
	{
		return;
	}

	const FText BodyPartName = AProtoCharacter::GetBodyPartDisplayName(BodyPart);
	if (!IsValid(ObservedCharacter))
	{
		ValueText->SetText(FText::Format(
			NSLOCTEXT("ProtoBodyConditionMenu", "BodyPartMissingCharacterFormat", "{0} 0/0"),
			BodyPartName));
		return;
	}

	const int32 Condition = FMath::RoundToInt(ObservedCharacter->GetBodyPartCondition(BodyPart));
	const int32 MaxCondition = FMath::Max(1, FMath::RoundToInt(ObservedCharacter->GetMaxBodyPartCondition()));
	if (ObservedCharacter->IsBodyPartCrippled(BodyPart))
	{
		ValueText->SetText(FText::Format(
			NSLOCTEXT("ProtoBodyConditionMenu", "BodyPartCrippledFormat", "{0} {1}/{2} CRIPPLED"),
			BodyPartName,
			FText::AsNumber(Condition),
			FText::AsNumber(MaxCondition)));
		return;
	}

	ValueText->SetText(FText::Format(
		NSLOCTEXT("ProtoBodyConditionMenu", "BodyPartConditionFormat", "{0} {1}/{2}"),
		BodyPartName,
		FText::AsNumber(Condition),
		FText::AsNumber(MaxCondition)));
}
