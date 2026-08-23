// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Conversation/ProtoConversationTypes.h"
#include "Engine/DataAsset.h"
#include "ProtoConversationData.generated.h"

UCLASS()
class PROTO_API UProtoConversationData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Conversation|Validation")
	TArray<FText> ValidateData() const;

	UFUNCTION(BlueprintPure, Category="Proto|Conversation")
	FProtoConversationTopic GetStartingTopic() const;

	UFUNCTION(BlueprintPure, Category="Proto|Conversation")
	bool FindTopic(FName TopicId, FProtoConversationTopic& OutTopic) const;

	UFUNCTION(BlueprintPure, Category="Proto|Conversation")
	TArray<FProtoConversationTopic> GetResponsesForTopic(FName ParentTopicId) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Conversation")
	FName ConversationId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Conversation")
	FText SpeakerDisplayName = FText::GetEmpty();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Conversation")
	TArray<FProtoConversationTopic> Topics;
};
