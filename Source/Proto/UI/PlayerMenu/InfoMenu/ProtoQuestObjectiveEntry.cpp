// Sarillo Creative Co.


#include "UI/PlayerMenu/InfoMenu/ProtoQuestObjectiveEntry.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UProtoQuestObjectiveEntry::SetObjective(const FText& ObjectiveTextToDisplay, bool bCompleted, bool bDisabled)
{
	if (IsValid(ObjectiveStatusImage))
	{
		ObjectiveStatusImage->SetBrush(bCompleted ? CompletedObjectiveBrush : IncompleteObjectiveBrush);
	}

	if (IsValid(ObjectiveText))
	{
		ObjectiveText->SetText(ObjectiveTextToDisplay);
	}

	SetIsEnabled(!bDisabled);
	SetRenderOpacity(bDisabled ? 0.45f : 1.f);
}
