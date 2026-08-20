// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "ProtoQuestEntry.generated.h"

class UButton;
class UImage;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoQuestEntryClicked, FProtoActiveQuest, Quest);

UCLASS()
class PROTO_API UProtoQuestEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Quests")
	void SetQuest(const FProtoActiveQuest& NewQuest, bool bIsCurrentQuest);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Quests")
	FOnProtoQuestEntryClicked OnQuestEntryClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> QuestButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> QuestStatusImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuestNameText;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Quests", meta=(AllowPrivateAccess="true"))
	FProtoActiveQuest Quest;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Quests", meta=(AllowPrivateAccess="true"))
	bool bCurrentQuest = false;

	UFUNCTION()
	void HandleQuestButtonClicked();
};
