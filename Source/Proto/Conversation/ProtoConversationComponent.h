// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoConversationComponent.generated.h"

class AProtoPlayerController;
class UProtoConversationData;

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoConversationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoConversationComponent();

	UFUNCTION(BlueprintPure, Category="Proto|Conversation")
	UProtoConversationData* GetConversationData() const { return ConversationData; }

	UFUNCTION(BlueprintCallable, Category="Proto|Conversation")
	void SetConversationData(UProtoConversationData* NewConversationData);

	UFUNCTION(BlueprintCallable, Category="Proto|Conversation")
	void SetCanStartConversation(bool bNewCanStartConversation);

	UFUNCTION(BlueprintPure, Category="Proto|Conversation")
	bool CanStartConversation() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Conversation")
	bool StartConversation(AProtoPlayerController* PlayerController);

	UFUNCTION(BlueprintPure, Category="Proto|Conversation")
	bool HasSelectedOneTimeTopic(FName TopicId) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Conversation")
	void MarkOneTimeTopicSelected(FName TopicId);

private:
	UPROPERTY(Transient)
	TObjectPtr<UProtoConversationData> ConversationData;

	UPROPERTY(Transient)
	bool bCanStartConversation = true;

	UPROPERTY(Transient)
	TSet<FName> SelectedOneTimeTopicIds;
};
