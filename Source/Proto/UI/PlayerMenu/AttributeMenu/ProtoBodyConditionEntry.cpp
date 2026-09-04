// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoBodyConditionEntry.h"

#include "Components/TextBlock.h"
#include "InputCoreTypes.h"
#include "Input/Reply.h"

FReply UProtoBodyConditionEntry::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton && BodyPart != EProtoBodyPart::None)
	{
		OnBodyPartRightClicked.Broadcast(BodyPart);
		return FReply::Handled();
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UProtoBodyConditionEntry::SetBodyPart(EProtoBodyPart NewBodyPart, const FText& DisplayText)
{
	BodyPart = NewBodyPart;

	if (IsValid(BodyPartText))
	{
		BodyPartText->SetText(DisplayText);
	}
}
