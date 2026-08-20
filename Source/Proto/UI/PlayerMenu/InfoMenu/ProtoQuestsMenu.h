// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "ProtoQuestsMenu.generated.h"

class UProtoQuestComponent;
class UProtoQuestEntry;
class UProtoQuestObjectiveEntry;
class UScrollBox;
class UTextBlock;

UCLASS()
class PROTO_API UProtoQuestsMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Quests")
	void SetQuestComponent(UProtoQuestComponent* NewQuestComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Quests")
	void RefreshQuests();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Quests")
	TSubclassOf<UProtoQuestEntry> QuestEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Quests")
	TSubclassOf<UProtoQuestObjectiveEntry> QuestObjectiveEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Quests|Entries")
	FMargin QuestEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Quests|Entries")
	FMargin QuestObjectiveEntryPadding = FMargin(0.f);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> QuestScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedQuestNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedQuestTypeText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> QuestObjectiveScrollBox;

	UPROPERTY(Transient)
	TObjectPtr<UProtoQuestComponent> QuestComponent;

	UPROPERTY(Transient)
	FProtoActiveQuest SelectedQuest;

	UFUNCTION()
	void HandleQuestsChanged();

	UFUNCTION()
	void HandleQuestEntryClicked(FProtoActiveQuest Quest);

	void SetSelectedQuest(const FProtoActiveQuest& Quest);
	void ClearSelectedQuest();
	void RefreshSelectedQuestInfo();
	FText GetQuestTypeText(EProtoQuestType QuestType) const;
};
