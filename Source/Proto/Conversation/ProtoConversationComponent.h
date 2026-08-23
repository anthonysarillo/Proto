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

	UFUNCTION(BlueprintPure, Category="Proto|Conversation")
	bool CanStartConversation() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Conversation")
	bool StartConversation(AProtoPlayerController* PlayerController);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoConversationData> ConversationData;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Conversation", meta=(AllowPrivateAccess="true"))
	bool bCanStartConversation = true;
};
