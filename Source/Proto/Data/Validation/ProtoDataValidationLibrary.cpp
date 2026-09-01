// Sarillo Creative Co.


#include "Data/Validation/ProtoDataValidationLibrary.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Contact/ProtoContactableData.h"
#include "Conversation/ProtoConversationData.h"
#include "Data/Access/ProtoAccessData.h"
#include "Data/Appearance/ProtoAppearanceData.h"
#include "Data/Attributes/ProtoChallengeData.h"
#include "Data/Attributes/ProtoPerkData.h"
#include "Data/Crime/ProtoCrimeData.h"
#include "Data/Crafting/ProtoCraftingSpecData.h"
#include "Data/Devices/ProtoDeviceData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/World/ProtoBehaviorData.h"
#include "Data/World/ProtoCreatureData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/World/ProtoNonPlayerData.h"
#include "Data/World/ProtoTribeData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Loot/ProtoLootTableData.h"
#include "Data/Locations/ProtoLocationData.h"
#include "Data/Quests/ProtoQuestData.h"
#include "Data/Vendors/ProtoVendorData.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Modules/ModuleManager.h"
#include "Subsystems/ProtoSaveSubsystem.h"

TArray<FText> UProtoDataValidationLibrary::ValidateProtoDataAsset(const UObject* DataAsset)
{
	if (const UProtoItemData* ItemData = Cast<UProtoItemData>(DataAsset))
	{
		return ItemData->ValidateData();
	}

	if (const UProtoContactableData* ContactableData = Cast<UProtoContactableData>(DataAsset))
	{
		return ContactableData->ValidateData();
	}

	if (const UProtoAccessData* AccessData = Cast<UProtoAccessData>(DataAsset))
	{
		return AccessData->ValidateData();
	}

	if (const UProtoCraftingSpecData* CraftingSpecData = Cast<UProtoCraftingSpecData>(DataAsset))
	{
		return CraftingSpecData->ValidateData();
	}

	if (const UProtoAppearanceData* AppearanceData = Cast<UProtoAppearanceData>(DataAsset))
	{
		return AppearanceData->ValidateData();
	}

	if (const UProtoQuestData* QuestData = Cast<UProtoQuestData>(DataAsset))
	{
		return QuestData->ValidateData();
	}

	if (const UProtoLocationData* LocationData = Cast<UProtoLocationData>(DataAsset))
	{
		return LocationData->ValidateData();
	}

	if (const UProtoLootTableData* LootTableData = Cast<UProtoLootTableData>(DataAsset))
	{
		return LootTableData->ValidateData();
	}

	if (const UProtoTalentData* TalentData = Cast<UProtoTalentData>(DataAsset))
	{
		return TalentData->ValidateData();
	}

	if (const UProtoPerkData* PerkData = Cast<UProtoPerkData>(DataAsset))
	{
		return PerkData->ValidateData();
	}

	if (const UProtoChallengeData* ChallengeData = Cast<UProtoChallengeData>(DataAsset))
	{
		return ChallengeData->ValidateData();
	}

	if (const UProtoTribeData* TribeData = Cast<UProtoTribeData>(DataAsset))
	{
		return TribeData->ValidateData();
	}

	if (const UProtoCrimeData* CrimeData = Cast<UProtoCrimeData>(DataAsset))
	{
		return CrimeData->ValidateData();
	}

	if (const UProtoEnemyData* EnemyData = Cast<UProtoEnemyData>(DataAsset))
	{
		return EnemyData->ValidateData();
	}

	if (const UProtoBehaviorData* BehaviorData = Cast<UProtoBehaviorData>(DataAsset))
	{
		return BehaviorData->ValidateData();
	}

	if (const UProtoCreatureData* CreatureData = Cast<UProtoCreatureData>(DataAsset))
	{
		return CreatureData->ValidateData();
	}

	if (const UProtoNonPlayerData* NonPlayerData = Cast<UProtoNonPlayerData>(DataAsset))
	{
		return NonPlayerData->ValidateData();
	}

	if (const UProtoEventData* EventData = Cast<UProtoEventData>(DataAsset))
	{
		return EventData->ValidateData();
	}

	if (const UProtoDeviceData* DeviceData = Cast<UProtoDeviceData>(DataAsset))
	{
		return DeviceData->ValidateData();
	}

	if (const UProtoVendorData* VendorData = Cast<UProtoVendorData>(DataAsset))
	{
		return VendorData->ValidateData();
	}

	if (const UProtoConversationData* ConversationData = Cast<UProtoConversationData>(DataAsset))
	{
		return ConversationData->ValidateData();
	}

	return TArray<FText>();
}

FProtoDataValidationResult UProtoDataValidationLibrary::ValidateAllProtoDataAssets()
{
	return ValidateProtoDataAssetsInPath(FName(TEXT("/Game/Proto")));
}

FProtoDataValidationResult UProtoDataValidationLibrary::ValidateAllProtoDataAndCurrentWorld(const UObject* WorldContextObject)
{
	FProtoDataValidationResult Result = ValidateAllProtoDataAssets();

	UWorld* World = IsValid(WorldContextObject)
		? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull)
		: nullptr;
	UGameInstance* GameInstance = IsValid(World) ? World->GetGameInstance() : nullptr;
	const UProtoSaveSubsystem* SaveSubsystem = IsValid(GameInstance) ? GameInstance->GetSubsystem<UProtoSaveSubsystem>() : nullptr;
	if (!IsValid(SaveSubsystem))
	{
		Result.Warnings.Add(NSLOCTEXT("ProtoDataValidation", "MissingSaveSubsystem", "Current world validation skipped: Save subsystem is invalid."));
		Result.WarningCount = Result.Warnings.Num();
		Result.bPassed = false;
		return Result;
	}

	const TArray<FText> WorldWarnings = SaveSubsystem->ValidateCurrentWorldStateIds(WorldContextObject);
	for (const FText& WorldWarning : WorldWarnings)
	{
		Result.Warnings.Add(FText::Format(
			NSLOCTEXT("ProtoDataValidation", "WorldWarningFormat", "World: {0}"),
			WorldWarning));
	}

	Result.WarningCount = Result.Warnings.Num();
	Result.bPassed = Result.WarningCount == 0;

	if (Result.bPassed)
	{
		UE_LOG(LogTemp, Log, TEXT("Proto full validation passed. CheckedAssets=%d."), Result.CheckedAssetCount);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Proto full validation found %d warning(s). CheckedAssets=%d."),
			Result.WarningCount,
			Result.CheckedAssetCount);
	}

	return Result;
}

FProtoDataValidationResult UProtoDataValidationLibrary::ValidateProtoDataAssetsInPath(FName PackagePath)
{
	FProtoDataValidationResult Result;

	if (PackagePath.IsNone())
	{
		Result.Warnings.Add(NSLOCTEXT("ProtoDataValidation", "MissingPackagePath", "PackagePath is None."));
		Result.WarningCount = Result.Warnings.Num();
		Result.bPassed = false;
		return Result;
	}

	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
	IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

	TArray<FAssetData> AssetDataList;
	AssetRegistry.GetAssetsByPath(PackagePath, AssetDataList, true);

	for (const FAssetData& AssetData : AssetDataList)
	{
		UObject* Asset = AssetData.GetAsset();
		if (!IsValid(Asset) || !IsSupportedProtoDataAsset(Asset))
		{
			continue;
		}

		++Result.CheckedAssetCount;

		const TArray<FText> AssetWarnings = ValidateProtoDataAsset(Asset);
		for (const FText& AssetWarning : AssetWarnings)
		{
			Result.Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoDataValidation", "AssetWarningFormat", "{0}: {1}"),
				FText::FromName(AssetData.AssetName),
				AssetWarning));
		}
	}

	Result.WarningCount = Result.Warnings.Num();
	Result.bPassed = Result.WarningCount == 0;

	if (Result.bPassed)
	{
		UE_LOG(LogTemp, Log, TEXT("Proto data validation passed. CheckedAssets=%d Path=%s."),
			Result.CheckedAssetCount,
			*PackagePath.ToString());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Proto data validation found %d warning(s). CheckedAssets=%d Path=%s."),
			Result.WarningCount,
			Result.CheckedAssetCount,
			*PackagePath.ToString());

		for (const FText& Warning : Result.Warnings)
		{
			UE_LOG(LogTemp, Warning, TEXT("%s"), *Warning.ToString());
		}
	}

	return Result;
}

bool UProtoDataValidationLibrary::IsSupportedProtoDataAsset(const UObject* DataAsset)
{
	return DataAsset->IsA<UProtoItemData>()
		|| DataAsset->IsA<UProtoContactableData>()
		|| DataAsset->IsA<UProtoAccessData>()
		|| DataAsset->IsA<UProtoCraftingSpecData>()
		|| DataAsset->IsA<UProtoAppearanceData>()
		|| DataAsset->IsA<UProtoQuestData>()
		|| DataAsset->IsA<UProtoLocationData>()
		|| DataAsset->IsA<UProtoLootTableData>()
		|| DataAsset->IsA<UProtoTalentData>()
		|| DataAsset->IsA<UProtoPerkData>()
		|| DataAsset->IsA<UProtoChallengeData>()
		|| DataAsset->IsA<UProtoTribeData>()
		|| DataAsset->IsA<UProtoCrimeData>()
		|| DataAsset->IsA<UProtoEnemyData>()
		|| DataAsset->IsA<UProtoBehaviorData>()
		|| DataAsset->IsA<UProtoCreatureData>()
		|| DataAsset->IsA<UProtoNonPlayerData>()
		|| DataAsset->IsA<UProtoEventData>()
		|| DataAsset->IsA<UProtoDeviceData>()
		|| DataAsset->IsA<UProtoVendorData>()
		|| DataAsset->IsA<UProtoConversationData>();
}
