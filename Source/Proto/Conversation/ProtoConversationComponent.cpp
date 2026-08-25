// Sarillo Creative Co.

#include "Conversation/ProtoConversationComponent.h"

#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Conversation/ProtoConversationData.h"

UProtoConversationComponent::UProtoConversationComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoConversationComponent::SetConversationData(UProtoConversationData* NewConversationData)
{
	ConversationData = NewConversationData;
}

void UProtoConversationComponent::SetCanStartConversation(bool bNewCanStartConversation)
{
	bCanStartConversation = bNewCanStartConversation;
}

bool UProtoConversationComponent::CanStartConversation() const
{
	return bCanStartConversation && IsValid(ConversationData);
}

bool UProtoConversationComponent::StartConversation(AProtoPlayerController* PlayerController)
{
	if (!CanStartConversation() || !IsValid(PlayerController))
	{
		return false;
	}

	PlayerController->ShowConversationMenu(GetOwner());
	return true;
}

bool UProtoConversationComponent::HasSelectedOneTimeTopic(FName TopicId) const
{
	return TopicId != NAME_None && SelectedOneTimeTopicIds.Contains(TopicId);
}

void UProtoConversationComponent::MarkOneTimeTopicSelected(FName TopicId)
{
	if (TopicId != NAME_None)
	{
		SelectedOneTimeTopicIds.Add(TopicId);
	}
}
