// Sarillo Creative Co.

#include "Data/Access/ProtoAccessData.h"

#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Crime/ProtoCrimeData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Items/ProtoCollectibleData.h"
#include "Data/World/ProtoTribeData.h"

TArray<FText> UProtoAccessData::ValidateData() const
{
	TArray<FText> Warnings;

	if (AccessId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "MissingAccessId", "AccessId is None."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "MissingDisplayName", "DisplayName is empty."));
	}

	if (bRequiresHumanCheck && RequiredHumanValue < 1)
	{
		Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "InvalidHumanRequirement", "Human check requires a value of at least 1."));
	}

	if (bRequiresTalentCheck)
	{
		if (!IsValid(RequiredTalent))
		{
			Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "MissingTalentRequirement", "Talent check is enabled but RequiredTalent is not set."));
		}

		if (RequiredTalentValue < 1)
		{
			Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "InvalidTalentRequirement", "Talent check requires a value of at least 1."));
		}
	}

	for (int32 RouteIndex = 0; RouteIndex < AccessRoutes.Num(); ++RouteIndex)
	{
		const FProtoCheckRoute& AccessRoute = AccessRoutes[RouteIndex];
		if (AccessRoute.HumanChecks.IsEmpty() && AccessRoute.TalentChecks.IsEmpty())
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoAccessValidation", "EmptyAccessRoute", "AccessRoutes[{0}] has no HumanChecks or TalentChecks."),
				FText::AsNumber(RouteIndex)));
		}

		for (int32 CheckIndex = 0; CheckIndex < AccessRoute.HumanChecks.Num(); ++CheckIndex)
		{
			if (AccessRoute.HumanChecks[CheckIndex].RequiredValue < 1)
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoAccessValidation", "InvalidRouteHumanRequirement", "AccessRoutes[{0}].HumanChecks[{1}] requires a value of at least 1."),
					FText::AsNumber(RouteIndex),
					FText::AsNumber(CheckIndex)));
			}
		}

		for (int32 CheckIndex = 0; CheckIndex < AccessRoute.TalentChecks.Num(); ++CheckIndex)
		{
			const FProtoTalentCheck& TalentCheck = AccessRoute.TalentChecks[CheckIndex];
			if (!IsValid(TalentCheck.TalentData))
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoAccessValidation", "MissingRouteTalentRequirement", "AccessRoutes[{0}].TalentChecks[{1}] has no TalentData."),
					FText::AsNumber(RouteIndex),
					FText::AsNumber(CheckIndex)));
			}

			if (TalentCheck.RequiredValue < 1)
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoAccessValidation", "InvalidRouteTalentRequirement", "AccessRoutes[{0}].TalentChecks[{1}] requires a value of at least 1."),
					FText::AsNumber(RouteIndex),
					FText::AsNumber(CheckIndex)));
			}
		}
	}

	if (bStartsLocked && bCanBeLockpicked)
	{
		if (LockDifficulty == EProtoLockDifficulty::None)
		{
			Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "MissingLockDifficulty", "Lock can be picked but LockDifficulty is None."));
		}

		if (!IsValid(LocksmithTalent))
		{
			Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "MissingLocksmithTalent", "Lock can be picked but LocksmithTalent is not set."));
		}
	}

	if (IsValid(KeyItem.Get()))
	{
		const UProtoCollectibleData* KeyCollectibleData = Cast<UProtoCollectibleData>(KeyItem.Get());
		if (!IsValid(KeyCollectibleData) || KeyCollectibleData->CollectibleItemType != EProtoCollectibleItemType::Key)
		{
			Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "InvalidKeyItem", "KeyItem should be a Collectible item with CollectibleItemType set to Key."));
		}
	}

	const bool bHasOwnedTribe =
		OwnerTribe.IsValid()
		|| (IsValid(OwnerTribeData.Get()) && OwnerTribeData->TribeTag.IsValid())
		|| (IsValid(CrimeData.Get()) && CrimeData->OwnerTribe.IsValid())
		|| (IsValid(CrimeData.Get()) && IsValid(CrimeData->OwnerTribeData.Get()) && CrimeData->OwnerTribeData->TribeTag.IsValid());
	if (bOwned && !bHasOwnedTribe)
	{
		Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "MissingOwnerTribe", "Owned access has no OwnerTribe or OwnerTribeData."));
	}

	if (bOwned && !IsValid(CrimeData) && CrimeWitnessRadius <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "InvalidCrimeWitnessRadius", "Owned access has CrimeWitnessRadius at 0, so the crime can never be witnessed."));
	}

	if (bOwned
		&& !IsValid(CrimeData)
		&& !IsValid(EventToRecordOnIllegalAccess.Get())
		&& !IsValid(WitnessedCrimeEvent.Get())
		&& !IsValid(UnwitnessedCrimeEvent.Get()))
	{
		Warnings.Add(NSLOCTEXT("ProtoAccessValidation", "MissingIllegalAccessEvent", "Owned access has no crime event. Witnesses can still react, but Honor/Respect will not change."));
	}

	return Warnings;
}
