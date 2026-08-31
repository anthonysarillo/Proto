// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Conversation/ProtoConversationTypes.h"
#include "ProtoConversationMenu.generated.h"

class AActor;
class AProtoPlayerController;
class AProtoPlayerState;
struct FProtoActiveQuest;
class UButton;
class UProtoConversationComponent;
class UProtoConversationData;
class UProtoEventData;
class UProtoHumanComponent;
class UProtoItemData;
class UProtoTalentComponent;
class UScrollBox;
class UTextBlock;
class UWidget;
class UWidgetSwitcher;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoConversationResponseClicked, FProtoConversationTopic, ResponseTopic);

UCLASS()
class PROTO_API UProtoConversationResponseEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Conversation")
	void SetResponseTopic(const FProtoConversationTopic& NewResponseTopic, AProtoPlayerState* InteractingPlayerState, bool bAlreadySelected);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Conversation")
	FOnProtoConversationResponseClicked OnResponseClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ResponseButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ResponseText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> HumanCheckText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TalentCheckText;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Conversation", meta=(AllowPrivateAccess="true"))
	FProtoConversationTopic ResponseTopic;

	FText BuildHumanCheckText(const FProtoConversationTopic& Topic, const UProtoHumanComponent* HumanComponent) const;
	FText BuildTalentCheckText(const FProtoConversationTopic& Topic, const UProtoTalentComponent* TalentComponent) const;
	bool CanSelectResponse(const FProtoConversationTopic& Topic, const UProtoHumanComponent* HumanComponent, const UProtoTalentComponent* TalentComponent, bool bAlreadySelected) const;
	FText GetHumanAttributeDisplayName(EProtoHumanAttribute HumanAttribute) const;
	static void SetCheckText(UTextBlock* CheckTextBlock, const FText& CheckText);

	UFUNCTION()
	void HandleResponseButtonClicked();
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoConversationClosed);

UCLASS()
class PROTO_API UProtoConversationMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Conversation")
	void StartConversation(AActor* NewSpeakerActor, UProtoConversationData* NewConversationData);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Conversation")
	void EndConversation();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Conversation")
	void ResumeConversationAfterVendor();

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Conversation")
	FOnProtoConversationClosed OnConversationClosed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation")
	TSubclassOf<UProtoConversationResponseEntry> ResponseEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation|Entries")
	FMargin ResponseEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation|Entries")
	TEnumAsByte<EHorizontalAlignment> ResponseEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation|Entries")
	TEnumAsByte<EVerticalAlignment> ResponseEntryVerticalAlignment = VAlign_Fill;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SpeakerNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> ConversationSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> SpeakerLineWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SpeakerLineText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> ResponseListWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> ResponseScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CloseButton;

	UPROPERTY(Transient)
	TObjectPtr<AActor> SpeakerActor;

	UPROPERTY(Transient)
	TObjectPtr<UProtoConversationData> ConversationData;

	FName CurrentTopicId = NAME_None;
	FName ReturnToParentTopicIdAfterSpeakerLine = NAME_None;
	FTimerHandle SpeakerLineTimerHandle;
	bool bPendingEndAfterSpeakerLine = false;
	bool bPendingOpenVendorAfterSpeakerLine = false;
	bool bPendingIntimidateSpeakerOnClose = false;
	float PendingIntimidationFleeSeconds = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation|Speaker Line", meta=(AllowPrivateAccess="true", ClampMin="0.001"))
	float SpeakerLineSecondsPerCharacter = 0.045f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation|Speaker Line", meta=(AllowPrivateAccess="true", ClampMin="0.1"))
	float MinimumSpeakerLineDisplayTime = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation|Speaker Line", meta=(AllowPrivateAccess="true", ClampMin="0.1"))
	float MaximumSpeakerLineDisplayTime = 7.f;

	void ShowTopic(const FProtoConversationTopic& Topic);
	int32 RebuildResponses();
	void ShowResponsesForCurrentTopic();
	float CalculateSpeakerLineDisplayTime(const FText& SpeakerLine) const;
	FText ResolveSpeakerName() const;
	AProtoPlayerController* GetProtoPlayerController() const;
	AProtoPlayerState* GetProtoPlayerState() const;
	UProtoConversationComponent* GetSpeakerConversationComponent() const;
	bool CanSelectResponse(const FProtoConversationTopic& ResponseTopic) const;
	bool DoesTopicPassConditions(const FProtoConversationTopic& Topic) const;
	bool HasRecordedEvent(const UProtoEventData* EventData) const;
	bool HasInventoryItem(const UProtoItemData* ItemData, int32 RequiredQuantity) const;
	bool DoesQuestMatchStatus(bool bFoundQuest, const FProtoActiveQuest& Quest, EProtoConversationQuestStatusCondition RequiredStatus, int32 RequiredStageNumber) const;
	void ApplyTopicActions(const FProtoConversationTopic& Topic);
	void ApplyPendingConversationIntimidation();

	UFUNCTION()
	void HandleResponseClicked(FProtoConversationTopic ResponseTopic);

	UFUNCTION()
	void HandleCloseButtonClicked();
};
