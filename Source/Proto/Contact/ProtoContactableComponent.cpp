// Sarillo Creative Co.

#include "Contact/ProtoContactableComponent.h"

#include "Contact/ProtoContactableData.h"

UProtoContactableComponent::UProtoContactableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoContactableComponent::BeginPlay()
{
	Super::BeginPlay();
	ApplyContactableData();
}

void UProtoContactableComponent::ApplyContactableData()
{
	if (!IsValid(ContactableData))
	{
		return;
	}

	ContactableType = ContactableData->ContactableType;
	DisplayName = ContactableData->DisplayName;
	ActionText = ContactableData->ActionText;
	PromptDetailText = ContactableData->PromptDetailText;
	bCanContact = ContactableData->bCanContact;
}

void UProtoContactableComponent::SetRuntimeContactInfo(EProtoContactableType NewContactableType, const FText& NewDisplayName, const FText& NewActionText, const FText& NewPromptDetailText, bool bNewCanContact)
{
	ContactableType = NewContactableType;
	DisplayName = NewDisplayName;
	ActionText = NewActionText;
	PromptDetailText = NewPromptDetailText;
	bCanContact = bNewCanContact;
}

bool UProtoContactableComponent::Contact(AActor* ContactingActor)
{
	ApplyContactableData();

	if (!bCanContact || !IsValid(ContactingActor) || !IsValid(GetOwner()))
	{
		return false;
	}

	OnContacted.Broadcast(this, ContactingActor);
	HandleContacted(ContactingActor);

	UE_LOG(LogTemp, Log, TEXT("Contacted %s by %s. Type=%d Action=%s Name=%s."),
		*GetNameSafe(GetOwner()),
		*GetNameSafe(ContactingActor),
		static_cast<int32>(ContactableType),
		*ActionText.ToString(),
		*DisplayName.ToString());

	return true;
}

void UProtoContactableComponent::HandleContacted_Implementation(AActor* ContactingActor)
{
}
