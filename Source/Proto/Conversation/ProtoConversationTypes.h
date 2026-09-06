// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Data/Rewards/ProtoRewardTypes.h"
#include "GameplayTagContainer.h"
#include "Types/ProtoCheckTypes.h"
#include "ProtoConversationTypes.generated.h"

class UProtoEventData;
class UProtoItemData;
class UProtoQuestData;
class UProtoTalentData;
class UProtoTribeData;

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

UENUM(BlueprintType)
enum class EProtoConversationServiceAction : uint8
{
	None,
	FullyHealPlayer
};

UENUM(BlueprintType)
enum class EProtoConversationQuestStatusCondition : uint8
{
	Any,
	Inactive,
	Active,
	Completed,
	Failed
};

USTRUCT(BlueprintType)
struct FProtoConversationConditions
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Quest")
	bool bRequiresQuestStatus = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Quest", meta=(EditCondition="bRequiresQuestStatus"))
	TObjectPtr<UProtoQuestData> RequiredQuest = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Quest", meta=(EditCondition="bRequiresQuestStatus"))
	EProtoConversationQuestStatusCondition RequiredQuestStatus = EProtoConversationQuestStatusCondition::Active;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Quest", meta=(EditCondition="bRequiresQuestStatus", ClampMin="0"))
	int32 RequiredQuestStageNumber = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Event")
	bool bRequiresRecordedEvent = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Event", meta=(EditCondition="bRequiresRecordedEvent"))
	TObjectPtr<UProtoEventData> RequiredRecordedEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Event")
	bool bRequiresEventNotRecorded = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Event", meta=(EditCondition="bRequiresEventNotRecorded"))
	TObjectPtr<UProtoEventData> RequiredUnrecordedEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Respect")
	bool bRequiresRespectRange = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Respect", meta=(EditCondition="bRequiresRespectRange", ClampMin="-1000", ClampMax="1000"))
	int32 MinimumRespect = -1000;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Respect", meta=(EditCondition="bRequiresRespectRange", ClampMin="-1000", ClampMax="1000"))
	int32 MaximumRespect = 1000;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Honor")
	bool bRequiresHonorRange = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Honor", meta=(EditCondition="bRequiresHonorRange"))
	TObjectPtr<UProtoTribeData> RequiredHonorTribe = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Honor", meta=(EditCondition="bRequiresHonorRange", ClampMin="-100", ClampMax="100"))
	int32 MinimumHonor = -100;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Honor", meta=(EditCondition="bRequiresHonorRange", ClampMin="-100", ClampMax="100"))
	int32 MaximumHonor = 100;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Player")
	bool bRequiresPlayerLevel = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Player", meta=(EditCondition="bRequiresPlayerLevel", ClampMin="1"))
	int32 MinimumPlayerLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Inventory")
	bool bRequiresItem = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Inventory", meta=(EditCondition="bRequiresItem"))
	TObjectPtr<UProtoItemData> RequiredItem = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Inventory", meta=(EditCondition="bRequiresItem", ClampMin="1"))
	int32 RequiredItemQuantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Inventory")
	bool bRequiresCurrency = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions|Inventory", meta=(EditCondition="bRequiresCurrency", ClampMin="0"))
	int32 RequiredCurrency = 0;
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

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Service")
	EProtoConversationServiceAction ServiceAction = EProtoConversationServiceAction::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Service", meta=(EditCondition="ServiceAction!=EProtoConversationServiceAction::None", EditConditionHides, ClampMin="0"))
	int32 ServiceCost = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Service", meta=(EditCondition="ServiceAction!=EProtoConversationServiceAction::None", EditConditionHides))
	bool bEndConversationOnServiceSuccess = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	bool bIntimidatesSpeaker = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	bool bSelectOnce = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation", meta=(EditCondition="bSelectOnce"))
	bool bHideAfterSelected = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation")
	TObjectPtr<UProtoEventData> EventToRecord = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Reward")
	FProtoRewardBundle RewardBundle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Quest")
	EProtoConversationQuestAction QuestAction = EProtoConversationQuestAction::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Quest", meta=(EditCondition="QuestAction!=EProtoConversationQuestAction::None", EditConditionHides))
	TObjectPtr<UProtoQuestData> QuestData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Quest", meta=(EditCondition="QuestAction==EProtoConversationQuestAction::AdvanceByEvent", EditConditionHides))
	FGameplayTag QuestEventTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Conditions")
	FProtoConversationConditions Conditions;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks")
	TArray<FProtoHumanCheck> HumanChecks;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks")
	TArray<FProtoTalentCheck> TalentChecks;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks")
	bool bDisableWhenChecksFail = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks|Legacy")
	bool bRequiresHumanCheck = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks|Legacy", meta=(EditCondition="bRequiresHumanCheck"))
	EProtoHumanAttribute RequiredHumanAttribute = EProtoHumanAttribute::Muscle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks|Legacy", meta=(EditCondition="bRequiresHumanCheck", ClampMin="1", ClampMax="10"))
	int32 RequiredHumanValue = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks|Legacy")
	bool bRequiresTalentCheck = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks|Legacy", meta=(EditCondition="bRequiresTalentCheck"))
	TObjectPtr<UProtoTalentData> RequiredTalent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation|Checks|Legacy", meta=(EditCondition="bRequiresTalentCheck", ClampMin="1", ClampMax="100"))
	int32 RequiredTalentValue = 1;
};
