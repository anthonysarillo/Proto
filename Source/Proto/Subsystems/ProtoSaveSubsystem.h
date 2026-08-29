// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Save/ProtoSaveGame.h"
#include "ProtoSaveSubsystem.generated.h"

UCLASS()
class PROTO_API UProtoSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool SaveManual(APlayerController* PlayerController, const FString& CharacterId, const FString& CharacterName);

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool QuickSave(APlayerController* PlayerController, const FString& CharacterId, const FString& CharacterName);

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool AutoSave(APlayerController* PlayerController, const FString& CharacterId, const FString& CharacterName);

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool OverwriteSave(APlayerController* PlayerController, const FProtoSaveMetadata& SaveMetadata);

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool LoadSave(APlayerController* PlayerController, const FString& SlotName);

	UFUNCTION(BlueprintCallable, Category="Proto|Save|Travel")
	bool PrepareTravelSnapshot(APlayerController* PlayerController, const FString& CharacterId, const FString& CharacterName);

	UFUNCTION(BlueprintPure, Category="Proto|Save|Travel")
	bool HasPendingTravelSnapshot() const { return IsValid(PendingTravelSnapshot); }

	UFUNCTION(BlueprintCallable, Category="Proto|Save|Travel")
	bool ApplyPendingTravelSnapshot(APlayerController* PlayerController);

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	void SetPendingLoadSlot(const FString& SlotName);

	UFUNCTION(BlueprintPure, Category="Proto|Save")
	bool HasPendingLoadSlot() const { return !PendingLoadSlotName.IsEmpty(); }

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool ConsumePendingLoadSlot(FString& OutSlotName);

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool DoesSaveExist(const FString& SlotName) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool DeleteSave(const FString& SlotName);

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	TArray<FProtoSaveMetadata> GetKnownSaves() const { return KnownSaves; }

	UFUNCTION(BlueprintPure, Category="Proto|Save")
	bool HasAnySave() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool GetMostRecentSaveMetadata(FProtoSaveMetadata& OutMetadata) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	FString GetQuickSaveSlotName(const FString& CharacterId) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	FString GetAutoSaveSlotName(const FString& CharacterId, int32 AutoSaveIndex) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	FString GetManualSaveSlotName(const FString& CharacterId, int32 ManualSaveIndex) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Save|World")
	void MarkWorldItemDestroyed(FName WorldStateId);

	UFUNCTION(BlueprintCallable, Category="Proto|Save|World|Validation", meta=(WorldContext="WorldContextObject"))
	TArray<FText> ValidateCurrentWorldStateIds(const UObject* WorldContextObject) const;

private:
	bool SaveToSlot(APlayerController* PlayerController, const FString& CharacterId, const FString& CharacterName, EProtoSaveSlotType SlotType, int32 SaveIndex);
	UProtoSaveGame* BuildSaveGame(APlayerController* PlayerController, const FString& CharacterId, const FString& CharacterName, EProtoSaveSlotType SlotType, int32 SaveIndex, const FString& SlotName);
	bool ApplySaveGame(APlayerController* PlayerController, const UProtoSaveGame* SaveGame, bool bRestorePlayerLocation = true);
	FProtoSavedWorldState BuildWorldState(UWorld* World) const;
	void ApplyWorldState(UWorld* World, const FProtoSavedWorldState& WorldState);
	FName GetCurrentMapName(UWorld* World) const;
	int32 GetNextManualSaveIndex(const FString& CharacterId) const;
	int32 GetNextAutoSaveIndex(const FString& CharacterId);
	void RememberSave(const FProtoSaveMetadata& Metadata);
	void TrimManualSaves(const FString& CharacterId);
	void LoadCatalog();
	void SaveCatalog() const;
	FString BuildSlotName(const FString& CharacterId, const FString& SlotSuffix) const;

	UPROPERTY()
	TArray<FProtoSaveMetadata> KnownSaves;

	UPROPERTY()
	TMap<FString, int32> NextAutoSaveIndexByCharacter;

	UPROPERTY()
	FString PendingLoadSlotName;

	UPROPERTY()
	TObjectPtr<UProtoSaveGame> PendingTravelSnapshot;

	UPROPERTY()
	TArray<FName> DestroyedWorldItemIds;

	UPROPERTY(EditAnywhere, Category="Proto|Save", meta=(ClampMin="1"))
	int32 MaxManualSavesPerCharacter = 100;

	UPROPERTY(EditAnywhere, Category="Proto|Save", meta=(ClampMin="1"))
	int32 AutoSaveSlotCount = 3;

	static constexpr int32 UserIndex = 0;
};
