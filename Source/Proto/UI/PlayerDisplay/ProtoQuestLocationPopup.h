// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoQuestLocationPopup.generated.h"

class UImage;
class USoundBase;
class UTextBlock;
class UWidget;
class UWidgetSwitcher;

UENUM(BlueprintType)
enum class EProtoQuestLocationPopupType : uint8
{
	QuestAdded,
	QuestCompleted,
	QuestFailed,
	ObjectiveUpdated,
	LocationDiscovered
};

USTRUCT(BlueprintType)
struct FProtoQuestLocationPopupMessage
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup")
	EProtoQuestLocationPopupType PopupType = EProtoQuestLocationPopupType::QuestAdded;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup")
	FText PrimaryText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup")
	FText SecondaryText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup")
	bool bObjectiveCompleted = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(ClampMin="0.1"))
	float DisplayTime = 6.f;
};

UCLASS()
class PROTO_API UProtoQuestLocationPopup : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestAdded(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestCompleted(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestFailed(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestObjective(const FText& ObjectiveText, bool bCompleted, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestObjectiveAdvanced(const FText& ObjectiveText, bool bCompleted, const FText& NextObjectiveText, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueLocationDiscovered(const FText& LocationName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void ClearQuestLocationMessages();

protected:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|QuestLocationPopup")
	void K2_OnQuestLocationPopupShown(EProtoQuestLocationPopupType PopupType, const FText& PrimaryText);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|QuestLocationPopup")
	void K2_OnQuestLocationPopupHidden();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> QuestLocationSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> QuestAddedWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuestAddedTitleText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuestAddedNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> ObjectiveUpdatedWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> ObjectiveStatusImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ObjectiveText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> NextObjectiveText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> NextObjectiveStatusImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> LocationDiscoveredWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LocationDiscoveredTitleText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LocationDiscoveredNameText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true", ClampMin="0.1"))
	float DefaultDisplayTime = 6.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	FText QuestAddedTitle = NSLOCTEXT("ProtoQuestLocationPopup", "QuestAddedTitle", "Quest Added");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	FText QuestCompletedTitle = NSLOCTEXT("ProtoQuestLocationPopup", "QuestCompletedTitle", "Quest Completed");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	FText QuestFailedTitle = NSLOCTEXT("ProtoQuestLocationPopup", "QuestFailedTitle", "Quest Failed");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	FText LocationDiscoveredTitle = NSLOCTEXT("ProtoQuestLocationPopup", "LocationDiscoveredTitle", "Location Discovered");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	FText CompletedObjectiveFormat = NSLOCTEXT("ProtoQuestLocationPopup", "CompletedObjectiveFormat", "COMPLETED: {0}");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	FSlateBrush ObjectiveIncompleteBrush;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	FSlateBrush ObjectiveCompletedBrush;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USoundBase> QuestAddedSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USoundBase> ObjectiveUpdatedSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USoundBase> LocationDiscoveredSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|QuestLocationPopup", meta=(AllowPrivateAccess="true"))
	bool bHideWidgetWhenEmpty = true;

	UPROPERTY()
	TArray<FProtoQuestLocationPopupMessage> MessageQueue;

	FTimerHandle CurrentMessageTimerHandle;
	bool bShowingMessage = false;

	void QueueMessage(EProtoQuestLocationPopupType PopupType, const FText& PrimaryText, const FText& SecondaryText, bool bObjectiveCompleted, float DisplayTimeOverride);
	void ShowNextMessage();
	void HideCurrentMessage();
	void ApplyMessageToWidgets(const FProtoQuestLocationPopupMessage& QueuedMessage);
	void PlayPopupSound(EProtoQuestLocationPopupType PopupType) const;
};
