// Sarillo Creative Co.

#include "Data/Crime/ProtoCrimeData.h"

#include "Data/Events/ProtoEventData.h"
#include "Data/World/ProtoTribeData.h"

namespace
{
void ValidateEventPair(
	TArray<FText>& Warnings,
	const UProtoEventData* WitnessedEvent,
	const UProtoEventData* UnwitnessedEvent,
	const FText& CrimeName)
{
	if (!IsValid(WitnessedEvent) && !IsValid(UnwitnessedEvent))
	{
		Warnings.Add(FText::Format(
			NSLOCTEXT("ProtoCrimeData", "MissingEventPair", "{0} has no witnessed or unwitnessed event."),
			CrimeName));
		return;
	}

	if (IsValid(WitnessedEvent) && !WitnessedEvent->EventTag.IsValid())
	{
		Warnings.Add(FText::Format(
			NSLOCTEXT("ProtoCrimeData", "WitnessedEventMissingTag", "{0} witnessed event has no EventTag."),
			CrimeName));
	}

	if (IsValid(UnwitnessedEvent) && !UnwitnessedEvent->EventTag.IsValid())
	{
		Warnings.Add(FText::Format(
			NSLOCTEXT("ProtoCrimeData", "UnwitnessedEventMissingTag", "{0} unwitnessed event has no EventTag."),
			CrimeName));
	}
}
}

TArray<FText> UProtoCrimeData::ValidateData() const
{
	TArray<FText> Warnings;

	if (CrimeId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoCrimeData", "MissingCrimeId", "CrimeId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoCrimeData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (!OwnerTribe.IsValid() && (!IsValid(OwnerTribeData.Get()) || !OwnerTribeData->TribeTag.IsValid()))
	{
		Warnings.Add(NSLOCTEXT("ProtoCrimeData", "MissingOwnerTribe", "OwnerTribe or OwnerTribeData is not set."));
	}

	if (WitnessRadius <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoCrimeData", "InvalidWitnessRadius", "WitnessRadius is 0, so crimes using this data can never be witnessed."));
	}

	ValidateEventPair(Warnings, WitnessedTheftEvent, UnwitnessedTheftEvent, NSLOCTEXT("ProtoCrimeData", "Theft", "Theft"));
	ValidateEventPair(Warnings, WitnessedIllegalAccessEvent, UnwitnessedIllegalAccessEvent, NSLOCTEXT("ProtoCrimeData", "IllegalAccess", "Illegal Access"));
	ValidateEventPair(Warnings, WitnessedAssaultEvent, UnwitnessedAssaultEvent, NSLOCTEXT("ProtoCrimeData", "Assault", "Assault"));
	ValidateEventPair(Warnings, WitnessedMurderEvent, UnwitnessedMurderEvent, NSLOCTEXT("ProtoCrimeData", "Murder", "Murder"));

	return Warnings;
}
