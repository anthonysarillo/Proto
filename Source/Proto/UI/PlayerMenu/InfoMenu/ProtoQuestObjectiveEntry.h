// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoQuestObjectiveEntry.generated.h"

class UImage;
class UTextBlock;

UCLASS()
class PROTO_API UProtoQuestObjectiveEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|Quests")
	void SetObjective(const FText& ObjectiveTextToDisplay, bool bCompleted, bool bDisabled);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Quests")
	FSlateBrush IncompleteObjectiveBrush;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Quests")
	FSlateBrush CompletedObjectiveBrush;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> ObjectiveStatusImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ObjectiveText;
};
