// Sarillo Creative Co.

#include "Conversation/ProtoConversationComponent.h"

#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Conversation/ProtoConversationData.h"

UProtoConversationComponent::UProtoConversationComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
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
