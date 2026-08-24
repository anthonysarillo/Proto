// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "GameplayTagContainer.h"
#include "ProtoConversationTypes.generated.h"

class UProtoEventData;
class UProtoQuestData;
class UProtoTalentData;

UENUM(BlueprintType)
enum class EProtoConversationEmotion : uint8
{
	Neutral,
	Happy,
	Angry,
	Sad,
	Afraid
};

UENUM(BlueprintType)
enum class EProtoConversationQuestAction : uint8
{
	None,
	StartQuest,
	AdvanceByEvent,
	CompleteQuest,
	FailQuest
};

USTRUCT(BlueprintType)
struct FProtoConversationTopic
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	FName TopicId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	FName ParentTopicId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	FText TopicText = FText::GetEmpty();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	EProtoConversationEmotion Emotion = EProtoConversationEmotion::Neutral;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation", meta=(ClampMin="0", ClampMax="100"))
	int32 EmotionValue = 50;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation", meta=(MultiLine="true"))
	FText SpeakerResponseText = FText::GetEmpty();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation", meta=(ClampMin="0"))
	int32 RowNumber = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	FName NextTopicId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	bool bStartsConversation = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	bool bEndsConversation = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	bool bOpensVendor = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	bool bSelectOnce = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation", meta=(EditCondition="bSelectOnce"))
	bool bHideAfterSelected = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	TObjectPtr<UProtoEventData> EventToRecord = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Quest")
	EProtoConversationQuestAction QuestAction = EProtoConversationQuestAction::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Quest", meta=(EditCondition="QuestAction!=EProtoConversationQuestAction::None", EditConditionHides))
	TObjectPtr<UProtoQuestData> QuestData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Quest", meta=(EditCondition="QuestAction==EProtoConversationQuestAction::AdvanceByEvent", EditConditionHides))
	FGameplayTag QuestEventTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks")
	bool bRequiresHumanCheck = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks", meta=(EditCondition="bRequiresHumanCheck||bRequiresTalentCheck"))
	bool bDisableWhenChecksFail = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks", meta=(EditCondition="bRequiresHumanCheck"))
	EProtoHumanAttribute RequiredHumanAttribute = EProtoHumanAttribute::Muscle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks", meta=(EditCondition="bRequiresHumanCheck", ClampMin="1", ClampMax="10"))
	int32 RequiredHumanValue = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks")
	bool bRequiresTalentCheck = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks", meta=(EditCondition="bRequiresTalentCheck"))
	TObjectPtr<UProtoTalentData> RequiredTalent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks", meta=(EditCondition="bRequiresTalentCheck", ClampMin="1", ClampMax="100"))
	int32 RequiredTalentValue = 1;
};
