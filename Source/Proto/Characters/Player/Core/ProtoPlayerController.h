// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Types/ProtoWorldStatusTypes.h"
#include "ProtoPlayerController.generated.h"


class AProtoPlayer;
class AProtoCharacter;
class AActor;
class AProtoCraftingStation;
class UProtoContactableComponent;
class UProtoConversationMenu;
class UProtoAccessComponent;
class AProtoDeviceActor;
class UProtoCraftingMenu;
class UProtoCollectibleData;
class UProtoDevicePopup;
class UProtoLootMenu;
class UProtoLockPopup;
class UProtoMainMenu;
class UProtoPlayerDisplay;
class UProtoPlayerMenu;
class UProtoPauseMenu;
class UProtoProgressionComponent;
class UProtoReadablePopup;
class UProtoTimeAdvancePopup;
class UProtoVendorMenu;
class UInputMappingContext;

struct FProtoWorldStatusEntry
{
	FText StatusText;
	EProtoWorldStatusType StatusType = EProtoWorldStatusType::None;
	FLinearColor StatusColor = FLinearColor::White;
	int32 Priority = 0;
	FProtoWorldStatusTextStyle TextStyle;
	float ExpirationTime = -1.f;
};

UENUM(BlueprintType)
enum class EProtoAutoSaveReason : uint8
{
	Sleep,
	Wait,
	Travel,
	Manual
};

UCLASS()
class PROTO_API AProtoPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AProtoPlayerController();
	virtual void Tick(float DeltaSeconds) override;
	
	// PlayerDisplay
	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerDisplay")
	void ShowPlayerDisplay();
	
	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerDisplay")
	void HidePlayerDisplay();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|GameplayPopup")
	void QueueGameplayPopupMessage(const FText& Message, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|WorldStatus")
	void SetWorldStatus(AActor* SourceActor, const FText& StatusText, EProtoWorldStatusType StatusType, FLinearColor StatusColor, int32 Priority = 0, float StatusLifetime = -1.f);

	void SetWorldStatusWithStyle(
		AActor* SourceActor,
		const FText& StatusText,
		EProtoWorldStatusType StatusType,
		FLinearColor StatusColor,
		int32 Priority,
		const FProtoWorldStatusTextStyle& TextStyle,
		float StatusLifetime = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|WorldStatus")
	void ClearWorldStatus(AActor* SourceActor);

	UFUNCTION(BlueprintPure, Category="Proto|UI|WorldStatus")
	bool HasWorldStatus(EProtoWorldStatusType StatusType) const;

	UFUNCTION(BlueprintPure, Category="Proto|UI|WorldStatus")
	EProtoWorldStatusType GetCurrentWorldStatusType() const { return CurrentWorldStatusType; }

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerDisplay")
	void ShowEnemyHealth(AProtoCharacter* EnemyCharacter);

	UFUNCTION(BlueprintCallable, Category="Proto|Combat")
	void SetCombatTarget(AProtoCharacter* NewCombatTarget);

	UFUNCTION(BlueprintCallable, Category="Proto|Combat")
	void ClearCombatTarget();

	UFUNCTION(BlueprintPure, Category="Proto|Combat")
	AProtoCharacter* GetCombatTarget() const { return CombatTarget.Get(); }

	UFUNCTION(BlueprintCallable, Category="Proto|UI|ExperiencePopup")
	void ShowExperiencePopup(
		int32 ExperienceGained,
		int32 PreviousPlayerLevel,
		int32 PreviousExperience,
		int32 PreviousExperienceRequiredForCurrentLevel,
		int32 PreviousExperienceRequiredForNextLevel,
		int32 CurrentPlayerLevel,
		int32 CurrentExperience,
		int32 ExperienceRequiredForCurrentLevel,
		int32 ExperienceRequiredForNextLevel,
		float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestAddedPopup(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestCompletedPopup(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestFailedPopup(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestObjectivePopup(const FText& ObjectiveText, bool bCompleted, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestObjectiveAdvancedPopup(const FText& ObjectiveText, bool bCompleted, const FText& NextObjectiveText, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueLocationDiscoveredPopup(const FText& LocationName, float DisplayTimeOverride = -1.f);

	// Save
	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool ManualSaveGame();

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool QuickSaveGame();

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool AutoSaveGame();

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool TryAutoSave(EProtoAutoSaveReason AutoSaveReason);

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	bool ShouldAutoSave(EProtoAutoSaveReason AutoSaveReason) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Save|Travel")
	bool PrepareTravelSnapshot();

	UFUNCTION(BlueprintCallable, Category="Proto|Time")
	bool WaitHours(int32 Hours);

	UFUNCTION(BlueprintCallable, Category="Proto|Time")
	bool SleepHours(int32 Hours);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Time")
	void ShowWaitMenuPopup();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Time")
	void ShowRestMenuPopup();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Time")
	void HideTimeAdvancePopup();

	// PlayerMenu
	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void TogglePlayerMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void ShowPlayerMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void HidePlayerMenu();

	UFUNCTION(BlueprintPure, Category="Proto|UI|PlayerMenu")
	bool IsPlayerMenuVisible() const { return bIsPlayerMenuVisible; }

	// PauseMenu
	UFUNCTION(BlueprintCallable, Category="Proto|UI|PauseMenu")
	void TogglePauseMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PauseMenu")
	void ShowPauseMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PauseMenu")
	void HidePauseMenu();

	UFUNCTION(BlueprintPure, Category="Proto|UI|PauseMenu")
	bool IsPauseMenuVisible() const { return bIsPauseMenuVisible; }

	// MainMenu
	UFUNCTION(BlueprintCallable, Category="Proto|UI|MainMenu")
	void ShowMainMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|MainMenu")
	void HideMainMenu();

	UFUNCTION(BlueprintPure, Category="Proto|UI|MainMenu")
	bool IsMainMenuVisible() const { return bIsMainMenuVisible; }

	UFUNCTION(BlueprintCallable, Category="Proto|Save")
	void SetSaveCharacterIdentity(const FString& NewCharacterId, const FString& NewCharacterName);
	
	// Contact
	UFUNCTION(BlueprintCallable, Category="Proto|Contact")
	bool ContactActor();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Loot")
	void ShowLootMenu(AActor* LootSource);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Loot")
	void HideLootMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Vendor")
	void ShowVendorMenu(AActor* VendorActor);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Vendor")
	void HideVendorMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Conversation")
	void ShowConversationMenu(AActor* SpeakerActor);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Conversation")
	void HideConversationMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Lock")
	void ShowLockPopup(UProtoAccessComponent* AccessComponent, UProtoContactableComponent* ContactableComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Lock")
	void HideLockPopup();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Device")
	void ShowDevicePopup(AProtoDeviceActor* DeviceActor);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Device")
	void HideDevicePopup();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Crafting")
	void ShowCraftingMenu(AProtoCraftingStation* CraftingStation);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Crafting")
	void HideCraftingMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Readable")
	void ShowReadablePopup(UProtoCollectibleData* ReadableData);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Readable")
	void HideReadablePopup();
	
protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	
private:
	// Proto | Input | MappingContexts
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|MappingContexts")
	TArray<TObjectPtr<UInputMappingContext>> ProtoContexts;
	
	// Proto | UI | PlayerDisplay
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|PlayerDisplay", meta=(AllowPrivateAccess = "true"))
	TObjectPtr<UProtoPlayerDisplay> PlayerDisplay;
	
	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|PlayerDisplay", meta=(AllowPrivateAccess = "true"))
	TSubclassOf<UProtoPlayerDisplay> PlayerDisplayClass;
	
	void CreatePlayerDisplay();
	void RefreshWorldStatus();
	bool IsWorldStatusExpired(const FProtoWorldStatusEntry& StatusEntry) const;
	
	bool IsPlayerDisplayVisible;
	TMap<TWeakObjectPtr<AActor>, FProtoWorldStatusEntry> WorldStatusEntries;
	EProtoWorldStatusType CurrentWorldStatusType = EProtoWorldStatusType::None;
	FString LastDisplayedWorldStatusText;
	FLinearColor LastDisplayedWorldStatusColor = FLinearColor::Transparent;
	float LastWorldStatusRefreshTime = -1000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|PlayerDisplay|Performance", meta=(AllowPrivateAccess="true", ClampMin="0.05"))
	float WorldStatusRefreshRate = 0.25f;

	// Proto | UI | PlayerMenu
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|PlayerMenu", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPlayerMenu> PlayerMenu;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|PlayerMenu", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoPlayerMenu> PlayerMenuClass;

	void CreatePlayerMenu();

	void BindProgressionComponent(UProtoProgressionComponent* NewProgressionComponent);

	UFUNCTION()
	void HandlePlayerLevelChanged(int32 OldLevel, int32 NewLevel);

	void ShowLevelUpTalentMenu();

	bool bIsPlayerMenuVisible = false;

	UPROPERTY(Transient)
	TObjectPtr<UProtoProgressionComponent> ProgressionComponent;

	FTimerHandle LevelUpTalentMenuTimerHandle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|PlayerMenu|LevelUp", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float LevelUpTalentMenuDelay = 5.f;

	// Proto | UI | PauseMenu
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|PauseMenu", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPauseMenu> PauseMenu;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|PauseMenu", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoPauseMenu> PauseMenuClass;

	void CreatePauseMenu();

	UFUNCTION()
	void HandlePauseMenuCloseRequested();

	bool bIsPauseMenuVisible = false;

	// Proto | UI | MainMenu
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoMainMenu> MainMenu;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoMainMenu> MainMenuClass;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	bool bShowMainMenuOnBeginPlay = false;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|MainMenu", meta=(AllowPrivateAccess="true"))
	TArray<FName> MainMenuMapNames = { TEXT("ProtoMainMenuMap") };

	void CreateMainMenu();
	bool IsCurrentMapMainMenuMap() const;
	bool ShouldBlockInGameActions() const;
	void ApplyGameplayInputMode();
	bool HandleLockedContactable(UProtoContactableComponent* FocusedContactable);
	bool CanOpenLivingCharacterLoot(const AProtoCharacter* CharacterLootSource) const;
	void ApplyPendingCharacterCreationData();
	bool AdvancePlayerTime(int32 Hours, bool bSleeping);
	void RestorePlayerHealthToFull();

	bool bIsMainMenuVisible = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Time", meta=(AllowPrivateAccess="true", ClampMin="1", ClampMax="24"))
	int32 MaxTimeAdvanceHours = 24;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Time", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 FullRestHours = 8;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|Time", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoTimeAdvancePopup> TimeAdvancePopup;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|Time", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoTimeAdvancePopup> WaitMenuPopupClass;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|Time", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoTimeAdvancePopup> RestMenuPopupClass;

	UFUNCTION()
	void HandleTimeAdvancePopupClosed();

	void ShowTimeAdvancePopup(TSubclassOf<UProtoTimeAdvancePopup> PopupClass, bool bSleeping);

	bool bIsTimeAdvancePopupVisible = false;

	// Proto | UI | Lock
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|Lock", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoLockPopup> LockPopup;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|Lock", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoLockPopup> LockPopupClass;

	void CreateLockPopup();

	UFUNCTION()
	void HandleLockPopupUnlocked();

	UFUNCTION()
	void HandleLockPopupCanceled();

	bool bIsLockPopupVisible = false;
	TWeakObjectPtr<UProtoAccessComponent> PendingLockAccessComponent;
	TWeakObjectPtr<UProtoContactableComponent> PendingLockContactableComponent;

	// Proto | UI | Device
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|Device", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoDevicePopup> DevicePopup;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|Device", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoDevicePopup> DevicePopupClass;

	void CreateDevicePopup();

	UFUNCTION()
	void HandleDevicePopupClosed();

	bool bIsDevicePopupVisible = false;

	// Proto | UI | Crafting
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|Crafting", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoCraftingMenu> CraftingMenu;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|Crafting", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoCraftingMenu> CraftingMenuClass;

	void CreateCraftingMenu();

	UFUNCTION()
	void HandleCraftingMenuCloseRequested();

	bool bIsCraftingMenuVisible = false;

	// Proto | UI | Readable
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|Readable", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoReadablePopup> ReadablePopup;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|Readable", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoReadablePopup> ReadablePopupClass;

	UFUNCTION()
	void HandleReadablePopupClosed();

	bool bIsReadablePopupVisible = false;

	// Proto | UI | Loot
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|Loot", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoLootMenu> LootMenu;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|Loot", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoLootMenu> LootMenuClass;

	void CreateLootMenu();

	UFUNCTION()
	void HandleLootMenuCloseRequested();

	bool bIsLootMenuVisible = false;

	// Proto | UI | Vendor
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoVendorMenu> VendorMenu;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|Vendor", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoVendorMenu> VendorMenuClass;

	void CreateVendorMenu();

	UFUNCTION()
	void HandleVendorMenuCloseRequested();

	bool bIsVendorMenuVisible = false;
	bool bResumeConversationAfterVendor = false;

	// Proto | UI | Conversation
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoConversationMenu> ConversationMenu;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|Conversation", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoConversationMenu> ConversationMenuClass;

	void CreateConversationMenu();

	UFUNCTION()
	void HandleConversationMenuClosed();

	void UpdateConversationSpeakerFacing(float DeltaSeconds);

	bool bIsConversationMenuVisible = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ConversationSpeakerTurnRate = 360.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation|Camera", meta=(AllowPrivateAccess="true", ClampMin="1"))
	float ConversationCameraTargetHeight = 70.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Conversation|Camera", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ConversationCameraLookAtRate = 180.f;

	TWeakObjectPtr<AActor> ConversationSpeakerActor;
	FRotator PreConversationControlRotation = FRotator::ZeroRotator;
	bool bHasPreConversationControlRotation = false;
	
	// Proto | Combat
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Combat", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float CombatTargetClearDelay = 6.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Combat", meta=(AllowPrivateAccess="true"))
	bool bClearCombatTargetWhenTargetDies = true;

	TWeakObjectPtr<AProtoCharacter> CombatTarget;
	float LastCombatTargetTime = -1000.f;
	float LastCombatTargetRefreshTime = -1000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Combat", meta=(AllowPrivateAccess="true", ClampMin="0.01"))
	float CombatTargetRefreshRate = 0.2f;

	void UpdateCombatTarget();

	UFUNCTION()
	void HandleCombatTargetDied(AProtoCharacter* DeadCharacter);

	// Proto | Save
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save", meta=(AllowPrivateAccess="true"))
	FString SaveCharacterId = TEXT("DefaultCharacter");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save", meta=(AllowPrivateAccess="true"))
	FString SaveCharacterName = TEXT("Player");
	
	// Proto | Contact
	TWeakObjectPtr<UProtoContactableComponent> ThisContactable;
	TWeakObjectPtr<UProtoContactableComponent> LastContactable;
	TWeakObjectPtr<UProtoContactableComponent> LastDisplayedContactable;
	FString LastDisplayedContactActionText;
	FString LastDisplayedContactNameText;
	FString LastDisplayedContactDetailText;
	FLinearColor LastDisplayedContactActionColor = FLinearColor::Transparent;
	bool bLastDisplayedContactWasSteal = false;
	bool bContactPromptVisible = false;
	TWeakObjectPtr<AProtoCharacter> LastDisplayedEnemyHealthTarget;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Contact", meta=(AllowPrivateAccess = "true"))
	double ContactTraceLengthThirdPerson = 500.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Contact", meta=(AllowPrivateAccess = "true"))
	double ContactTraceLengthFirstPerson = 300.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Contact", meta=(AllowPrivateAccess = "true", ClampMin="0"))
	float ContactTraceRate = .1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Contact", meta=(AllowPrivateAccess = "true", ClampMin="0"))
	float ContactTraceRadius = 24.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Contact", meta=(AllowPrivateAccess = "true"))
	TEnumAsByte<ECollisionChannel> ContactTraceChannel;

	float LastContactTraceTime = -1000.f;
	
	void TraceForContactable();
	void ResetDisplayedContactPromptState();
};
