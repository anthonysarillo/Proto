// Sarillo Creative Co.

#include "Contact/ProtoContactableComponent.h"

#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Contact/ProtoContactableData.h"
#include "Data/Events/ProtoEventData.h"

UProtoContactableComponent::UProtoContactableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoContactableComponent::BeginPlay()
{
	Super::BeginPlay();
	if (!IsValid(ContactableData))
	{
		ContactableData = DefaultContactableData;
	}
	ApplyContactableData();
}

void UProtoContactableComponent::ApplyContactableData()
{
	if (!IsValid(ContactableData))
	{
		ContactableData = DefaultContactableData;
	}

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

void UProtoContactableComponent::SetContactableData(UProtoContactableData* NewContactableData)
{
	ContactableData = NewContactableData;
	ApplyContactableData();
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

	if (IsValid(ContactableData) && IsValid(ContactableData->EventToRecordOnContact))
	{
		if (AProtoPlayer* Player = Cast<AProtoPlayer>(ContactingActor))
		{
			AProtoPlayerState* ProtoPlayerState = Player->GetPlayerState<AProtoPlayerState>();
			UProtoEventComponent* EventComponent = IsValid(ProtoPlayerState)
				? ProtoPlayerState->GetEventComponent()
				: nullptr;
			if (IsValid(EventComponent))
			{
				EventComponent->RecordEvent(ContactableData->EventToRecordOnContact, Player, GetOwner());
			}
		}
	}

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
