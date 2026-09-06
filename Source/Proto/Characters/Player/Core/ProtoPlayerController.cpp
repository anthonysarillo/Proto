// Sarillo Creative Co.


#include "ProtoPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Characters/Player/Components/ProtoAppearanceComponent.h"
#include "Characters/Player/Components/ProtoActiveEffectComponent.h"
#include "Characters/Player/Components/ProtoConditionComponent.h"
#include "Characters/Player/Components/ProtoPlayerCameraComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"
#include "Contact/ProtoContactableComponent.h"
#include "Conversation/ProtoConversationComponent.h"
#include "Conversation/ProtoConversationData.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GAS/Attributes/ProtoAttributeSet.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/ProtoSaveSubsystem.h"
#include "Subsystems/ProtoCharacterCreationSubsystem.h"
#include "Subsystems/ProtoSettingsSubsystem.h"
#include "Subsystems/ProtoTimeSubsystem.h"
#include "UI/ProtoPlayerDisplay.h"
#include "UI/ProtoMainMenu.h"
#include "UI/ProtoLootMenu.h"
#include "UI/ProtoConversationMenu.h"
#include "UI/ProtoPlayerMenu.h"
#include "UI/ProtoPauseMenu.h"
#include "UI/ProtoVendorMenu.h"
#include "Data/Devices/ProtoDeviceData.h"
#include "Data/Items/ProtoCollectibleData.h"
#include "UI/Popups/ProtoDevicePopup.h"
#include "UI/Popups/ProtoLockPopup.h"
#include "UI/Popups/ProtoReadablePopup.h"
#include "UI/Popups/ProtoTimeAdvancePopup.h"
#include "UI/Popups/Crafting/ProtoCraftingMenu.h"
#include "World/Vendors/ProtoVendorComponent.h"
#include "World/Access/ProtoAccessComponent.h"
#include "World/Crafting/ProtoCraftingStation.h"
#include "World/Devices/ProtoDeviceActor.h"

namespace
{
	UProtoContactableComponent* ResolveContactableFromHit(const FHitResult& Hit)
	{
		AActor* HitActor = Hit.GetActor();
		if (!IsValid(HitActor))
		{
			return nullptr;
		}

		if (UProtoContactableComponent* ContactableComponent = HitActor->FindComponentByClass<UProtoContactableComponent>())
		{
			return ContactableComponent->CanContact() ? ContactableComponent : nullptr;
		}

		AActor* AttachedParent = HitActor->GetAttachParentActor();
		if (IsValid(AttachedParent))
		{
			if (UProtoContactableComponent* ContactableComponent = AttachedParent->FindComponentByClass<UProtoContactableComponent>())
			{
				return ContactableComponent->CanContact() ? ContactableComponent : nullptr;
			}
		}

		return nullptr;
	}
}

AProtoPlayerController::AProtoPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;
	ContactTraceChannel = ECC_Visibility;
	IsPlayerDisplayVisible = false;
}

void AProtoPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (IsCurrentMapMainMenuMap())
	{
		return;
	}
	
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	{
		if (IsValid(InputSubsystem))
		{
			for (UInputMappingContext* Context : ProtoContexts)
			{
				InputSubsystem->AddMappingContext(Context, 0);
			}
		}
	}
}

void AProtoPlayerController::BeginPlay()
{
	Super::BeginPlay();

	const bool bCurrentMapIsMainMenu = IsCurrentMapMainMenuMap();
	if (bCurrentMapIsMainMenu)
	{
		CreateMainMenu();
		ShowMainMenu();
		return;
	}

	if (bShowMainMenuOnBeginPlay)
	{
		UE_LOG(LogTemp, Warning, TEXT("bShowMainMenuOnBeginPlay ignored on gameplay map %s. Add the map to MainMenuMapNames if this is intended."), *GetWorld()->GetMapName());
	}

	CreatePlayerDisplay();
	ApplyPendingCharacterCreationData();
	BindProgressionComponent(GetPlayerState<AProtoPlayerState>() ? GetPlayerState<AProtoPlayerState>()->GetProgressionComponent() : nullptr);
	ApplyGameplayInputMode();
}

void AProtoPlayerController::SetSaveCharacterIdentity(const FString& NewCharacterId, const FString& NewCharacterName)
{
	if (!NewCharacterId.IsEmpty())
	{
		SaveCharacterId = NewCharacterId;
	}

	if (!NewCharacterName.IsEmpty())
	{
		SaveCharacterName = NewCharacterName;
	}
}

void AProtoPlayerController::BindProgressionComponent(UProtoProgressionComponent* NewProgressionComponent)
{
	if (ProgressionComponent == NewProgressionComponent)
	{
		return;
	}

	if (IsValid(ProgressionComponent))
	{
		ProgressionComponent->OnPlayerLevelChanged.RemoveDynamic(this, &ThisClass::HandlePlayerLevelChanged);
	}

	ProgressionComponent = NewProgressionComponent;

	if (IsValid(ProgressionComponent))
	{
		ProgressionComponent->OnPlayerLevelChanged.AddUniqueDynamic(this, &ThisClass::HandlePlayerLevelChanged);
	}
}

void AProtoPlayerController::HandlePlayerLevelChanged(int32 OldLevel, int32 NewLevel)
{
	if (NewLevel <= OldLevel || NewLevel % 2 != 0)
	{
		return;
	}

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(LevelUpTalentMenuTimerHandle);
		World->GetTimerManager().SetTimer(
			LevelUpTalentMenuTimerHandle,
			this,
			&ThisClass::ShowLevelUpTalentMenu,
			LevelUpTalentMenuDelay,
			false);
	}
}

void AProtoPlayerController::ShowLevelUpTalentMenu()
{
	if (ShouldBlockInGameActions())
	{
		return;
	}

	ShowPlayerMenu();
	if (IsValid(PlayerMenu))
	{
		PlayerMenu->ShowAttributeTalentsMenu();
	}
}

void AProtoPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const UWorld* World = GetWorld();
	if (!IsValid(World) || bIsMainMenuVisible)
	{
		return;
	}

	const float CurrentTime = World->GetTimeSeconds();
	if (CurrentTime - LastWorldStatusRefreshTime >= WorldStatusRefreshRate)
	{
		LastWorldStatusRefreshTime = CurrentTime;
		RefreshWorldStatus();
	}

	if (CurrentTime - LastCombatTargetRefreshTime >= CombatTargetRefreshRate)
	{
		LastCombatTargetRefreshTime = CurrentTime;
		UpdateCombatTarget();
	}

	if (bIsConversationMenuVisible)
	{
		UpdateConversationSpeakerFacing(DeltaSeconds);
		return;
	}

	if (CurrentTime - LastContactTraceTime >= ContactTraceRate)
	{
		LastContactTraceTime = CurrentTime;
		TraceForContactable();
	}
}

void AProtoPlayerController::CreatePlayerDisplay()
{
	PlayerDisplay = CreateWidget<UProtoPlayerDisplay>(this, PlayerDisplayClass);
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->AddToViewport(5);
		PlayerDisplay->SetOwningProtoPlayer(Cast<AProtoPlayer>(GetPawn()));
		PlayerDisplay->HideContactPrompt();
	}
}

void AProtoPlayerController::ShowPlayerDisplay()
{
	if (!IsValid(PlayerDisplay)) return;
	if (IsPlayerDisplayVisible && PlayerDisplay->GetVisibility() == ESlateVisibility::Visible) return;
	
	PlayerDisplay->SetVisibility(ESlateVisibility::Visible);
	IsPlayerDisplayVisible = true;
}

void AProtoPlayerController::HidePlayerDisplay()
{
	if (!IsValid(PlayerDisplay)) return;
	if (!IsPlayerDisplayVisible && PlayerDisplay->GetVisibility() == ESlateVisibility::Collapsed) return;
	
	PlayerDisplay->SetVisibility(ESlateVisibility::Collapsed);
	IsPlayerDisplayVisible = false;
}

void AProtoPlayerController::QueueGameplayPopupMessage(const FText& Message, float DisplayTimeOverride)
{
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->QueueGameplayPopupMessage(Message, DisplayTimeOverride);
	}
}

void AProtoPlayerController::SetWorldStatus(
	AActor* SourceActor,
	const FText& StatusText,
	EProtoWorldStatusType StatusType,
	FLinearColor StatusColor,
	int32 Priority,
	float StatusLifetime)
{
	SetWorldStatusWithStyle(SourceActor, StatusText, StatusType, StatusColor, Priority, FProtoWorldStatusTextStyle(), StatusLifetime);
}

void AProtoPlayerController::SetWorldStatusWithStyle(
	AActor* SourceActor,
	const FText& StatusText,
	EProtoWorldStatusType StatusType,
	FLinearColor StatusColor,
	int32 Priority,
	const FProtoWorldStatusTextStyle& TextStyle,
	float StatusLifetime)
{
	if (!IsValid(SourceActor) || StatusText.IsEmpty() || StatusType == EProtoWorldStatusType::None)
	{
		return;
	}

	FProtoWorldStatusEntry& StatusEntry = WorldStatusEntries.FindOrAdd(SourceActor);
	StatusEntry.StatusText = StatusText;
	StatusEntry.StatusType = StatusType;
	StatusEntry.StatusColor = StatusColor;
	StatusEntry.Priority = Priority;
	StatusEntry.TextStyle = TextStyle;
	StatusEntry.ExpirationTime = -1.f;
	if (StatusLifetime > 0.f)
	{
		if (const UWorld* World = GetWorld())
		{
			StatusEntry.ExpirationTime = World->GetTimeSeconds() + StatusLifetime;
		}
	}
	RefreshWorldStatus();
}

void AProtoPlayerController::ClearWorldStatus(AActor* SourceActor)
{
	if (IsValid(SourceActor))
	{
		WorldStatusEntries.Remove(SourceActor);
	}

	RefreshWorldStatus();
}

bool AProtoPlayerController::HasWorldStatus(EProtoWorldStatusType StatusType) const
{
	if (StatusType == EProtoWorldStatusType::None)
	{
		return false;
	}

	for (const TPair<TWeakObjectPtr<AActor>, FProtoWorldStatusEntry>& StatusPair : WorldStatusEntries)
	{
		if (StatusPair.Key.IsValid() && StatusPair.Value.StatusType == StatusType && !IsWorldStatusExpired(StatusPair.Value))
		{
			return true;
		}
	}

	return false;
}

void AProtoPlayerController::RefreshWorldStatus()
{
	AActor* BestSourceActor = nullptr;
	FProtoWorldStatusEntry BestStatusEntry;
	bool bFoundStatus = false;

	for (auto StatusIterator = WorldStatusEntries.CreateIterator(); StatusIterator; ++StatusIterator)
	{
		AActor* SourceActor = StatusIterator.Key().Get();
		if (!IsValid(SourceActor) || IsWorldStatusExpired(StatusIterator.Value()))
		{
			StatusIterator.RemoveCurrent();
			continue;
		}

		const FProtoWorldStatusEntry& StatusEntry = StatusIterator.Value();
		if (!bFoundStatus || StatusEntry.Priority > BestStatusEntry.Priority)
		{
			BestSourceActor = SourceActor;
			BestStatusEntry = StatusEntry;
			bFoundStatus = true;
		}
	}

	(void)BestSourceActor;

	if (!IsValid(PlayerDisplay))
	{
		return;
	}

	if (!bFoundStatus)
	{
		if (CurrentWorldStatusType == EProtoWorldStatusType::None)
		{
			return;
		}

		CurrentWorldStatusType = EProtoWorldStatusType::None;
		LastDisplayedWorldStatusText.Reset();
		LastDisplayedWorldStatusColor = FLinearColor::Transparent;
		PlayerDisplay->ClearWorldStatus();
		return;
	}

	const FString BestStatusText = BestStatusEntry.StatusText.ToString();
	if (CurrentWorldStatusType == BestStatusEntry.StatusType
		&& LastDisplayedWorldStatusText == BestStatusText
		&& LastDisplayedWorldStatusColor.Equals(BestStatusEntry.StatusColor, 0.001f))
	{
		return;
	}

	CurrentWorldStatusType = BestStatusEntry.StatusType;
	LastDisplayedWorldStatusText = BestStatusText;
	LastDisplayedWorldStatusColor = BestStatusEntry.StatusColor;
	PlayerDisplay->SetWorldStatusWithStyle(BestStatusEntry.StatusText, BestStatusEntry.StatusType, BestStatusEntry.StatusColor, BestStatusEntry.TextStyle);
}

bool AProtoPlayerController::IsWorldStatusExpired(const FProtoWorldStatusEntry& StatusEntry) const
{
	const UWorld* World = GetWorld();
	return IsValid(World)
		&& StatusEntry.ExpirationTime > 0.f
		&& World->GetTimeSeconds() >= StatusEntry.ExpirationTime;
}

void AProtoPlayerController::ShowEnemyHealth(AProtoCharacter* EnemyCharacter)
{
	if (IsValid(PlayerDisplay) && IsValid(EnemyCharacter))
	{
		PlayerDisplay->ShowEnemyHealth(EnemyCharacter);
	}
}

void AProtoPlayerController::SetCombatTarget(AProtoCharacter* NewCombatTarget)
{
	if (!IsValid(NewCombatTarget) || NewCombatTarget == GetPawn())
	{
		return;
	}

	if (NewCombatTarget->IsDead())
	{
		return;
	}

	const bool bSameCombatTarget = CombatTarget.Get() == NewCombatTarget;
	if (AProtoCharacter* PreviousCombatTarget = CombatTarget.Get())
	{
		if (PreviousCombatTarget != NewCombatTarget)
		{
			PreviousCombatTarget->OnDied.RemoveDynamic(this, &ThisClass::HandleCombatTargetDied);
		}
	}

	CombatTarget = NewCombatTarget;
	NewCombatTarget->OnDied.AddUniqueDynamic(this, &ThisClass::HandleCombatTargetDied);
	LastCombatTargetTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;

	FProtoWorldStatusTextStyle CombatTextStyle;
	CombatTextStyle.bOverrideTextColor = true;
	SetWorldStatusWithStyle(
		this,
		NSLOCTEXT("ProtoPlayerController", "CombatWorldStatus", "COMBAT"),
		EProtoWorldStatusType::Combat,
		FLinearColor(1.f, 0.f, 0.f, 1.f),
		100,
		CombatTextStyle);
	if (!bSameCombatTarget || LastDisplayedEnemyHealthTarget.Get() != NewCombatTarget)
	{
		ShowEnemyHealth(NewCombatTarget);
		LastDisplayedEnemyHealthTarget = NewCombatTarget;
		ResetDisplayedContactPromptState();
	}
}

void AProtoPlayerController::ClearCombatTarget()
{
	if (AProtoCharacter* CurrentCombatTarget = CombatTarget.Get())
	{
		CurrentCombatTarget->OnDied.RemoveDynamic(this, &ThisClass::HandleCombatTargetDied);
	}

	CombatTarget.Reset();
	LastDisplayedEnemyHealthTarget.Reset();
	LastCombatTargetTime = -1000.f;
	ClearWorldStatus(this);

	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->HideContactSwitcher();
	}
	ResetDisplayedContactPromptState();
}

void AProtoPlayerController::ShowExperiencePopup(
	int32 ExperienceGained,
	int32 PreviousPlayerLevel,
	int32 PreviousExperience,
	int32 PreviousExperienceRequiredForCurrentLevel,
	int32 PreviousExperienceRequiredForNextLevel,
	int32 CurrentPlayerLevel,
	int32 CurrentExperience,
	int32 ExperienceRequiredForCurrentLevel,
	int32 ExperienceRequiredForNextLevel,
	float DisplayTimeOverride)
{
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->ShowExperiencePopup(
			ExperienceGained,
			PreviousPlayerLevel,
			PreviousExperience,
			PreviousExperienceRequiredForCurrentLevel,
			PreviousExperienceRequiredForNextLevel,
			CurrentPlayerLevel,
			CurrentExperience,
			ExperienceRequiredForCurrentLevel,
			ExperienceRequiredForNextLevel,
			DisplayTimeOverride);
	}
}

void AProtoPlayerController::QueueQuestAddedPopup(const FText& QuestName, float DisplayTimeOverride)
{
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->QueueQuestAddedPopup(QuestName, DisplayTimeOverride);
	}
}

void AProtoPlayerController::QueueQuestCompletedPopup(const FText& QuestName, float DisplayTimeOverride)
{
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->QueueQuestCompletedPopup(QuestName, DisplayTimeOverride);
	}
}

void AProtoPlayerController::QueueQuestFailedPopup(const FText& QuestName, float DisplayTimeOverride)
{
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->QueueQuestFailedPopup(QuestName, DisplayTimeOverride);
	}
}

void AProtoPlayerController::QueueQuestObjectivePopup(const FText& ObjectiveText, bool bCompleted, float DisplayTimeOverride)
{
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->QueueQuestObjectivePopup(ObjectiveText, bCompleted, DisplayTimeOverride);
	}
}

void AProtoPlayerController::QueueQuestObjectiveAdvancedPopup(const FText& ObjectiveText, bool bCompleted, const FText& NextObjectiveText, float DisplayTimeOverride)
{
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->QueueQuestObjectiveAdvancedPopup(ObjectiveText, bCompleted, NextObjectiveText, DisplayTimeOverride);
	}
}

void AProtoPlayerController::QueueLocationDiscoveredPopup(const FText& LocationName, float DisplayTimeOverride)
{
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->QueueLocationDiscoveredPopup(LocationName, DisplayTimeOverride);
	}
}

bool AProtoPlayerController::ManualSaveGame()
{
	if (ShouldBlockInGameActions())
	{
		return false;
	}

	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (!IsValid(SaveSubsystem))
	{
		QueueGameplayPopupMessage(NSLOCTEXT("ProtoSave", "ManualSaveFailedMissingSubsystem", "Save failed."));
		return false;
	}

	const bool bSaved = SaveSubsystem->SaveManual(this, SaveCharacterId, SaveCharacterName);
	QueueGameplayPopupMessage(bSaved
		? NSLOCTEXT("ProtoSave", "ManualSaveSucceeded", "Game saved.")
		: NSLOCTEXT("ProtoSave", "ManualSaveFailed", "Save failed."));
	return bSaved;
}

bool AProtoPlayerController::QuickSaveGame()
{
	if (ShouldBlockInGameActions())
	{
		return false;
	}

	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (!IsValid(SaveSubsystem))
	{
		QueueGameplayPopupMessage(NSLOCTEXT("ProtoSave", "QuickSaveFailedMissingSubsystem", "Quicksave failed."));
		return false;
	}

	const bool bSaved = SaveSubsystem->QuickSave(this, SaveCharacterId, SaveCharacterName);
	QueueGameplayPopupMessage(bSaved
		? NSLOCTEXT("ProtoSave", "QuickSaveSucceeded", "Quicksaved.")
		: NSLOCTEXT("ProtoSave", "QuickSaveFailed", "Quicksave failed."));
	return bSaved;
}

bool AProtoPlayerController::AutoSaveGame()
{
	if (ShouldBlockInGameActions())
	{
		return false;
	}

	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (!IsValid(SaveSubsystem))
	{
		QueueGameplayPopupMessage(NSLOCTEXT("ProtoSave", "AutoSaveFailedMissingSubsystem", "Autosave failed."));
		return false;
	}

	const bool bSaved = SaveSubsystem->AutoSave(this, SaveCharacterId, SaveCharacterName);
	QueueGameplayPopupMessage(bSaved
		? NSLOCTEXT("ProtoSave", "AutoSaveSucceeded", "Autosaved.")
		: NSLOCTEXT("ProtoSave", "AutoSaveFailed", "Autosave failed."));
	return bSaved;
}

bool AProtoPlayerController::TryAutoSave(EProtoAutoSaveReason AutoSaveReason)
{
	if (!ShouldAutoSave(AutoSaveReason))
	{
		return false;
	}

	return AutoSaveGame();
}

bool AProtoPlayerController::ShouldAutoSave(EProtoAutoSaveReason AutoSaveReason) const
{
	if (AutoSaveReason == EProtoAutoSaveReason::Manual)
	{
		return true;
	}

	const UProtoSettingsSubsystem* SettingsSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSettingsSubsystem>()
		: nullptr;
	const FProtoGameplaySettings GameplaySettings = IsValid(SettingsSubsystem)
		? SettingsSubsystem->GetGameplaySettings()
		: FProtoGameplaySettings();

	switch (AutoSaveReason)
	{
	case EProtoAutoSaveReason::Sleep:
		return GameplaySettings.bSaveOnSleep;
	case EProtoAutoSaveReason::Wait:
		return GameplaySettings.bSaveOnWait;
	case EProtoAutoSaveReason::Travel:
		return GameplaySettings.bSaveOnTravel;
	case EProtoAutoSaveReason::Manual:
	default:
		return true;
	}
}

bool AProtoPlayerController::PrepareTravelSnapshot()
{
	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (!IsValid(SaveSubsystem))
	{
		UE_LOG(LogTemp, Warning, TEXT("PrepareTravelSnapshot failed: save subsystem missing."));
		return false;
	}

	return SaveSubsystem->PrepareTravelSnapshot(this, SaveCharacterId, SaveCharacterName);
}

void AProtoPlayerController::CreatePlayerMenu()
{
	PlayerMenu = CreateWidget<UProtoPlayerMenu>(this, PlayerMenuClass);
	if (IsValid(PlayerMenu))
	{
		PlayerMenu->AddToViewport(20);
		PlayerMenu->SetOwningProtoCharacter(Cast<AProtoCharacter>(GetPawn()));
		PlayerMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AProtoPlayerController::TogglePlayerMenu()
{
	if (bIsLootMenuVisible)
	{
		HideLootMenu();
		return;
	}

	if (bIsVendorMenuVisible)
	{
		HideVendorMenu();
		return;
	}

	if (bIsConversationMenuVisible)
	{
		HideConversationMenu();
		return;
	}

	if (ShouldBlockInGameActions())
	{
		return;
	}

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}
	else
	{
		ShowPlayerMenu();
	}
}

void AProtoPlayerController::ShowPlayerMenu()
{
	if (ShouldBlockInGameActions())
	{
		return;
	}

	if (!IsValid(PlayerMenu))
	{
		CreatePlayerMenu();
	}

	if (!IsValid(PlayerMenu))
	{
		return;
	}

	PlayerMenu->SetOwningProtoCharacter(Cast<AProtoCharacter>(GetPawn()));
	PlayerMenu->SetVisibility(ESlateVisibility::Visible);
	bIsPlayerMenuVisible = true;
	HidePlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(true);
	}

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(PlayerMenu->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AProtoPlayerController::CreatePauseMenu()
{
	if (!PauseMenuClass)
	{
		return;
	}

	PauseMenu = CreateWidget<UProtoPauseMenu>(this, PauseMenuClass);
	if (IsValid(PauseMenu))
	{
		PauseMenu->AddToViewport(30);
		PauseMenu->OnCloseRequested.AddUniqueDynamic(this, &ThisClass::HandlePauseMenuCloseRequested);
		PauseMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AProtoPlayerController::CreateMainMenu()
{
	if (!MainMenuClass)
	{
		return;
	}

	MainMenu = CreateWidget<UProtoMainMenu>(this, MainMenuClass);
	if (IsValid(MainMenu))
	{
		MainMenu->AddToViewport(40);
		MainMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AProtoPlayerController::ShowMainMenu()
{
	if (bIsLootMenuVisible)
	{
		HideLootMenu();
	}

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}

	if (bIsPauseMenuVisible)
	{
		HidePauseMenu();
	}

	if (bIsVendorMenuVisible)
	{
		HideVendorMenu();
	}

	if (bIsConversationMenuVisible)
	{
		HideConversationMenu();
	}

	if (bIsCraftingMenuVisible)
	{
		HideCraftingMenu();
	}
	if (bIsReadablePopupVisible)
	{
		HideReadablePopup();
	}

	if (!IsValid(MainMenu))
	{
		CreateMainMenu();
	}

	if (!IsValid(MainMenu))
	{
		return;
	}

	UGameplayStatics::SetGamePaused(this, false);
	MainMenu->SetVisibility(ESlateVisibility::Visible);
	bIsMainMenuVisible = true;
	HidePlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(true);
	}

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(MainMenu->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);
}

void AProtoPlayerController::HideMainMenu()
{
	if (!IsValid(MainMenu))
	{
		return;
	}

	MainMenu->SetVisibility(ESlateVisibility::Collapsed);
	bIsMainMenuVisible = false;
	if (!IsCurrentMapMainMenuMap())
	{
		ShowPlayerDisplay();
	}

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

bool AProtoPlayerController::IsCurrentMapMainMenuMap() const
{
	const UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return false;
	}

	FString CurrentMapString = World->GetMapName();
	CurrentMapString.RemoveFromStart(World->StreamingLevelsPrefix);
	const FName CurrentMapName(*CurrentMapString);
	return MainMenuMapNames.Contains(CurrentMapName);
}

bool AProtoPlayerController::ShouldBlockInGameActions() const
{
	return bIsMainMenuVisible || bIsLootMenuVisible || bIsVendorMenuVisible || bIsConversationMenuVisible || bIsTimeAdvancePopupVisible || bIsLockPopupVisible || bIsDevicePopupVisible || bIsCraftingMenuVisible || bIsReadablePopupVisible || IsCurrentMapMainMenuMap();
}

bool AProtoPlayerController::HandleLockedContactable(UProtoContactableComponent* FocusedContactable)
{
	if (!IsValid(FocusedContactable))
	{
		return false;
	}

	AActor* SourceActor = FocusedContactable->GetOwner();
	UProtoAccessComponent* AccessComponent = IsValid(SourceActor)
		? SourceActor->FindComponentByClass<UProtoAccessComponent>()
		: nullptr;
	if (!IsValid(AccessComponent) || !AccessComponent->IsLocked())
	{
		return false;
	}

	const FProtoAccessResult AccessResult = AccessComponent->TryAccess(GetPawn());
	if (AccessResult.bAllowed)
	{
		return false;
	}

	if (AccessResult.bCanAttemptLock)
	{
		ShowLockPopup(AccessComponent, FocusedContactable);
	}
	else if (!AccessResult.Message.IsEmpty())
	{
		QueueGameplayPopupMessage(AccessResult.Message);
	}

	return true;
}

bool AProtoPlayerController::CanOpenLivingCharacterLoot(const AProtoCharacter* CharacterLootSource) const
{
	if (!IsValid(CharacterLootSource) || CharacterLootSource->IsDead())
	{
		return false;
	}

	const UProtoContactableComponent* ContactableComponent = CharacterLootSource->FindComponentByClass<UProtoContactableComponent>();
	if (!IsValid(ContactableComponent) || ContactableComponent->GetContactableType() != EProtoContactableType::NonPlayer)
	{
		return false;
	}

	const AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn());
	return IsValid(ProtoPlayer)
		&& ProtoPlayer->IsStealthed()
		&& GetCurrentWorldStatusType() == EProtoWorldStatusType::Undetected;
}

void AProtoPlayerController::UpdateCombatTarget()
{
	AProtoCharacter* CurrentCombatTarget = CombatTarget.Get();
	if (!IsValid(CurrentCombatTarget))
	{
		return;
	}

	if (bClearCombatTargetWhenTargetDies && CurrentCombatTarget->IsDead())
	{
		ClearCombatTarget();
		return;
	}

	const UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return;
	}

	const float CurrentTime = World->GetTimeSeconds();
	if (CombatTargetClearDelay > 0.f && CurrentTime - LastCombatTargetTime >= CombatTargetClearDelay)
	{
		ClearCombatTarget();
		return;
	}

	if (LastDisplayedEnemyHealthTarget.Get() != CurrentCombatTarget)
	{
		ShowEnemyHealth(CurrentCombatTarget);
		LastDisplayedEnemyHealthTarget = CurrentCombatTarget;
		ResetDisplayedContactPromptState();
	}
}

void AProtoPlayerController::HandleCombatTargetDied(AProtoCharacter* DeadCharacter)
{
	if (DeadCharacter == CombatTarget.Get())
	{
		ClearCombatTarget();
	}
}

void AProtoPlayerController::ResetDisplayedContactPromptState()
{
	LastDisplayedContactable.Reset();
	LastDisplayedContactActionText.Reset();
	LastDisplayedContactNameText.Reset();
	LastDisplayedContactDetailText.Reset();
	LastDisplayedContactActionColor = FLinearColor::Transparent;
	bLastDisplayedContactWasSteal = false;
	bContactPromptVisible = false;
}

bool AProtoPlayerController::WaitHours(int32 Hours)
{
	if (!AdvancePlayerTime(Hours, false))
	{
		return false;
	}

	QueueGameplayPopupMessage(FText::Format(
		NSLOCTEXT("ProtoTime", "WaitedHours", "Waited {0} hour(s)."),
		FText::AsNumber(FMath::Clamp(Hours, 1, MaxTimeAdvanceHours))));
	TryAutoSave(EProtoAutoSaveReason::Wait);
	return true;
}

bool AProtoPlayerController::SleepHours(int32 Hours)
{
	if (!AdvancePlayerTime(Hours, true))
	{
		return false;
	}

	const int32 ClampedHours = FMath::Clamp(Hours, 1, MaxTimeAdvanceHours);
	if (ClampedHours >= FullRestHours)
	{
		RestorePlayerHealthToFull();
	}

	QueueGameplayPopupMessage(FText::Format(
		NSLOCTEXT("ProtoTime", "SleptHours", "Slept {0} hour(s)."),
		FText::AsNumber(ClampedHours)));
	TryAutoSave(EProtoAutoSaveReason::Sleep);
	return true;
}

void AProtoPlayerController::ShowWaitMenuPopup()
{
	ShowTimeAdvancePopup(WaitMenuPopupClass, false);
}

void AProtoPlayerController::ShowRestMenuPopup()
{
	ShowTimeAdvancePopup(RestMenuPopupClass, true);
}

void AProtoPlayerController::HideTimeAdvancePopup()
{
	if (!IsValid(TimeAdvancePopup))
	{
		return;
	}

	TimeAdvancePopup->SetVisibility(ESlateVisibility::Collapsed);
	TimeAdvancePopup->OnPopupClosed.RemoveDynamic(this, &ThisClass::HandleTimeAdvancePopupClosed);
	TimeAdvancePopup = nullptr;
	bIsTimeAdvancePopupVisible = false;
	ShowPlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AProtoPlayerController::HandleTimeAdvancePopupClosed()
{
	HideTimeAdvancePopup();
}

void AProtoPlayerController::ShowTimeAdvancePopup(TSubclassOf<UProtoTimeAdvancePopup> PopupClass, bool bSleeping)
{
	if (ShouldBlockInGameActions())
	{
		return;
	}

	if (!PopupClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowTimeAdvancePopup failed: popup class is not set."));
		return;
	}

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}
	if (bIsPauseMenuVisible)
	{
		HidePauseMenu();
	}

	TimeAdvancePopup = CreateWidget<UProtoTimeAdvancePopup>(this, PopupClass);
	if (!IsValid(TimeAdvancePopup))
	{
		return;
	}

	TimeAdvancePopup->OnPopupClosed.AddUniqueDynamic(this, &ThisClass::HandleTimeAdvancePopupClosed);
	TimeAdvancePopup->AddToViewport(80);
	TimeAdvancePopup->OpenTimeAdvancePopup(bSleeping ? EProtoTimeAdvanceMode::Sleep : EProtoTimeAdvanceMode::Wait);
	bIsTimeAdvancePopupVisible = true;
	HidePlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(true);
	}

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(TimeAdvancePopup->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AProtoPlayerController::ApplyGameplayInputMode()
{
	bIsMainMenuVisible = false;
	bIsPlayerMenuVisible = false;
	bIsPauseMenuVisible = false;
	bIsLootMenuVisible = false;
	bIsVendorMenuVisible = false;
	bIsConversationMenuVisible = false;
	bIsTimeAdvancePopupVisible = false;
	bIsLockPopupVisible = false;
	bIsDevicePopupVisible = false;
	bIsCraftingMenuVisible = false;

	UGameplayStatics::SetGamePaused(this, false);

	if (IsValid(MainMenu))
	{
		MainMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(PlayerMenu))
	{
		PlayerMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(PauseMenu))
	{
		PauseMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(LootMenu))
	{
		LootMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(VendorMenu))
	{
		VendorMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(ConversationMenu))
	{
		ConversationMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(TimeAdvancePopup))
	{
		TimeAdvancePopup->SetVisibility(ESlateVisibility::Collapsed);
		TimeAdvancePopup = nullptr;
	}
	if (IsValid(LockPopup))
	{
		LockPopup->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(DevicePopup))
	{
		DevicePopup->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (IsValid(CraftingMenu))
	{
		CraftingMenu->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
	ShowPlayerDisplay();
}

void AProtoPlayerController::CreateLockPopup()
{
	if (!LockPopupClass)
	{
		return;
	}

	LockPopup = CreateWidget<UProtoLockPopup>(this, LockPopupClass);
	if (IsValid(LockPopup))
	{
		LockPopup->AddToViewport(80);
		LockPopup->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AProtoPlayerController::ShowLockPopup(UProtoAccessComponent* AccessComponent, UProtoContactableComponent* ContactableComponent)
{
	if (!IsValid(AccessComponent))
	{
		return;
	}

	FText FailureMessage;
	if (!AccessComponent->CanAttemptLock(GetPawn(), FailureMessage))
	{
		if (!FailureMessage.IsEmpty())
		{
			QueueGameplayPopupMessage(FailureMessage);
		}
		return;
	}

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}
	if (bIsPauseMenuVisible)
	{
		HidePauseMenu();
	}
	if (bIsLootMenuVisible)
	{
		HideLootMenu();
	}
	if (bIsVendorMenuVisible)
	{
		HideVendorMenu();
	}
	if (bIsConversationMenuVisible)
	{
		HideConversationMenu();
	}
	if (bIsCraftingMenuVisible)
	{
		HideCraftingMenu();
	}

	if (!IsValid(LockPopup))
	{
		CreateLockPopup();
	}

	if (!IsValid(LockPopup))
	{
		QueueGameplayPopupMessage(AccessComponent->GetPromptDetailText());
		return;
	}

	PendingLockAccessComponent = AccessComponent;
	PendingLockContactableComponent = ContactableComponent;

	LockPopup->OnUnlocked.RemoveDynamic(this, &ThisClass::HandleLockPopupUnlocked);
	LockPopup->OnCanceled.RemoveDynamic(this, &ThisClass::HandleLockPopupCanceled);
	LockPopup->OnUnlocked.AddUniqueDynamic(this, &ThisClass::HandleLockPopupUnlocked);
	LockPopup->OnCanceled.AddUniqueDynamic(this, &ThisClass::HandleLockPopupCanceled);

	FText LockName = AccessComponent->GetAccessDisplayName();
	if (LockName.IsEmpty() && IsValid(AccessComponent->GetOwner()))
	{
		LockName = FText::FromString(AccessComponent->GetOwner()->GetName());
	}

	const AProtoPlayerState* ProtoPlayerState = GetPlayerState<AProtoPlayerState>();
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetPerkComponent() : nullptr;
	const int32 MaxLockAttempts = 1 + (IsValid(PerkComponent) ? PerkComponent->GetLockpickAttemptBonus() : 0);
	LockPopup->OpenLockPopup(LockName, AccessComponent->GetLockDifficultyText(), 12.f, MaxLockAttempts);
	LockPopup->SetVisibility(ESlateVisibility::Visible);
	bIsLockPopupVisible = true;
	HidePlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(true);
	}

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(LockPopup->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AProtoPlayerController::HideLockPopup()
{
	if (IsValid(LockPopup))
	{
		LockPopup->OnUnlocked.RemoveDynamic(this, &ThisClass::HandleLockPopupUnlocked);
		LockPopup->OnCanceled.RemoveDynamic(this, &ThisClass::HandleLockPopupCanceled);
		LockPopup->SetVisibility(ESlateVisibility::Collapsed);
	}

	PendingLockAccessComponent.Reset();
	PendingLockContactableComponent.Reset();
	bIsLockPopupVisible = false;
	ShowPlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AProtoPlayerController::HandleLockPopupUnlocked()
{
	UProtoAccessComponent* AccessComponent = PendingLockAccessComponent.Get();
	UProtoContactableComponent* ContactableComponent = PendingLockContactableComponent.Get();
	if (IsValid(AccessComponent))
	{
		AccessComponent->Unlock(GetPawn(), true);
	}

	HideLockPopup();

	if (IsValid(ContactableComponent))
	{
		ThisContactable = ContactableComponent;
		ContactActor();
	}
}

void AProtoPlayerController::HandleLockPopupCanceled()
{
	HideLockPopup();
}

void AProtoPlayerController::CreateDevicePopup()
{
	if (!DevicePopupClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("CreateDevicePopup skipped: DevicePopupClass is not set on %s."), *GetNameSafe(this));
		return;
	}

	DevicePopup = CreateWidget<UProtoDevicePopup>(this, DevicePopupClass);
	if (IsValid(DevicePopup))
	{
		DevicePopup->AddToViewport(80);
		DevicePopup->OnDevicePopupClosed.AddUniqueDynamic(this, &ThisClass::HandleDevicePopupClosed);
		DevicePopup->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AProtoPlayerController::ShowDevicePopup(AProtoDeviceActor* DeviceActor)
{
	if (!IsValid(DeviceActor) || !IsValid(DeviceActor->GetDeviceData()))
	{
		QueueGameplayPopupMessage(NSLOCTEXT("ProtoDevice", "MissingDeviceData", "This device does nothing."));
		return;
	}

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}
	if (bIsPauseMenuVisible)
	{
		HidePauseMenu();
	}
	if (bIsLootMenuVisible)
	{
		HideLootMenu();
	}
	if (bIsVendorMenuVisible)
	{
		HideVendorMenu();
	}
	if (bIsConversationMenuVisible)
	{
		HideConversationMenu();
	}
	if (bIsCraftingMenuVisible)
	{
		HideCraftingMenu();
	}

	if (!IsValid(DevicePopup))
	{
		CreateDevicePopup();
	}

	if (!IsValid(DevicePopup))
	{
		QueueGameplayPopupMessage(DeviceActor->GetDeviceData()->OpeningText);
		return;
	}

	AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn());
	DevicePopup->OpenDevicePopup(DeviceActor, DeviceActor->GetDeviceData(), ProtoPlayer);
	bIsDevicePopupVisible = true;
	HidePlayerDisplay();

	if (IsValid(ProtoPlayer))
	{
		ProtoPlayer->SetGameplayInputBlocked(true);
	}

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(DevicePopup->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AProtoPlayerController::HideDevicePopup()
{
	if (IsValid(DevicePopup))
	{
		DevicePopup->SetVisibility(ESlateVisibility::Collapsed);
	}

	bIsDevicePopupVisible = false;
	ShowPlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AProtoPlayerController::HandleDevicePopupClosed()
{
	HideDevicePopup();
}

void AProtoPlayerController::CreateCraftingMenu()
{
	if (!CraftingMenuClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("CreateCraftingMenu skipped: CraftingMenuClass is not set on %s."), *GetNameSafe(this));
		return;
	}

	CraftingMenu = CreateWidget<UProtoCraftingMenu>(this, CraftingMenuClass);
	if (IsValid(CraftingMenu))
	{
		CraftingMenu->AddToViewport(80);
		CraftingMenu->OnCloseRequested.AddUniqueDynamic(this, &ThisClass::HandleCraftingMenuCloseRequested);
		CraftingMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AProtoPlayerController::ShowCraftingMenu(AProtoCraftingStation* InCraftingStation)
{
	if (!IsValid(InCraftingStation))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowCraftingMenu failed: invalid crafting station."));
		return;
	}

	AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn());
	if (!IsValid(ProtoPlayer))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowCraftingMenu failed: player pawn is not valid."));
		return;
	}

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}
	if (bIsPauseMenuVisible)
	{
		HidePauseMenu();
	}
	if (bIsLootMenuVisible)
	{
		HideLootMenu();
	}
	if (bIsVendorMenuVisible)
	{
		HideVendorMenu();
	}
	if (bIsConversationMenuVisible)
	{
		HideConversationMenu();
	}
	if (bIsDevicePopupVisible)
	{
		HideDevicePopup();
	}
	if (bIsReadablePopupVisible)
	{
		HideReadablePopup();
	}

	if (!IsValid(CraftingMenu))
	{
		CreateCraftingMenu();
	}

	if (!IsValid(CraftingMenu))
	{
		QueueGameplayPopupMessage(NSLOCTEXT("ProtoCraftingMenu", "MissingCraftingMenu", "Crafting is unavailable."));
		return;
	}

	CraftingMenu->OpenCraftingMenu(InCraftingStation, ProtoPlayer);
	bIsCraftingMenuVisible = true;
	HidePlayerDisplay();

	ProtoPlayer->SetGameplayInputBlocked(true);
	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(CraftingMenu->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AProtoPlayerController::HideCraftingMenu()
{
	if (!IsValid(CraftingMenu))
	{
		return;
	}

	CraftingMenu->SetVisibility(ESlateVisibility::Collapsed);
	bIsCraftingMenuVisible = false;
	ShowPlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AProtoPlayerController::HandleCraftingMenuCloseRequested()
{
	HideCraftingMenu();
}

void AProtoPlayerController::ShowReadablePopup(UProtoCollectibleData* ReadableData)
{
	if (!IsValid(ReadableData) || !ReadableData->IsReadable())
	{
		QueueGameplayPopupMessage(NSLOCTEXT("ProtoReadable", "MissingReadableData", "There is nothing to read."));
		return;
	}

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}
	if (bIsPauseMenuVisible)
	{
		HidePauseMenu();
	}
	if (bIsLootMenuVisible)
	{
		HideLootMenu();
	}
	if (bIsVendorMenuVisible)
	{
		HideVendorMenu();
	}
	if (bIsConversationMenuVisible)
	{
		HideConversationMenu();
	}
	if (bIsDevicePopupVisible)
	{
		HideDevicePopup();
	}
	if (bIsCraftingMenuVisible)
	{
		HideCraftingMenu();
	}

	if (IsValid(ReadableData->AudioLogSound.Get()))
	{
		UGameplayStatics::PlaySound2D(this, ReadableData->AudioLogSound.Get());
	}

	if (ReadableData->ReadableBody.IsEmpty())
	{
		return;
	}

	if (!ReadablePopupClass)
	{
		QueueGameplayPopupMessage(ReadableData->ReadableBody);
		return;
	}

	if (!IsValid(ReadablePopup))
	{
		ReadablePopup = CreateWidget<UProtoReadablePopup>(this, ReadablePopupClass);
		if (IsValid(ReadablePopup))
		{
			ReadablePopup->AddToViewport(80);
			ReadablePopup->OnReadableClosed.AddUniqueDynamic(this, &ThisClass::HandleReadablePopupClosed);
		}
	}

	if (!IsValid(ReadablePopup))
	{
		QueueGameplayPopupMessage(ReadableData->ReadableBody);
		return;
	}

	const FText TitleText = !ReadableData->ReadableTitle.IsEmpty()
		? ReadableData->ReadableTitle
		: ReadableData->DisplayName;
	ReadablePopup->ConfigureReadable(TitleText, ReadableData->ReadableBody);
	ReadablePopup->SetVisibility(ESlateVisibility::Visible);
	bIsReadablePopupVisible = true;
	HidePlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(true);
	}

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(ReadablePopup->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AProtoPlayerController::HideReadablePopup()
{
	if (IsValid(ReadablePopup))
	{
		ReadablePopup->OnReadableClosed.RemoveDynamic(this, &ThisClass::HandleReadablePopupClosed);
		ReadablePopup->RemoveFromParent();
		ReadablePopup = nullptr;
	}

	bIsReadablePopupVisible = false;
	ShowPlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AProtoPlayerController::HandleReadablePopupClosed()
{
	HideReadablePopup();
}

void AProtoPlayerController::ApplyPendingCharacterCreationData()
{
	UProtoCharacterCreationSubsystem* CharacterCreationSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoCharacterCreationSubsystem>()
		: nullptr;
	if (!IsValid(CharacterCreationSubsystem) || !CharacterCreationSubsystem->HasPendingCharacterCreationData())
	{
		return;
	}

	FProtoCharacterCreationData CharacterCreationData;
	if (!CharacterCreationSubsystem->ConsumePendingCharacterCreationData(CharacterCreationData))
	{
		return;
	}

	if (AProtoPlayerState* ProtoPlayerState = GetPlayerState<AProtoPlayerState>())
	{
		ProtoPlayerState->ApplyCharacterCreationData(CharacterCreationData);
	}

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		if (UProtoAppearanceComponent* AppearanceComponent = ProtoPlayer->GetAppearanceComponent())
		{
			AppearanceComponent->ApplyCharacterCreationData(CharacterCreationData);
		}
	}

	SetSaveCharacterIdentity(CharacterCreationData.CharacterId, CharacterCreationData.CharacterName);
}

bool AProtoPlayerController::AdvancePlayerTime(int32 Hours, bool bSleeping)
{
	if (IsCurrentMapMainMenuMap() || bIsConversationMenuVisible || bIsLootMenuVisible || bIsVendorMenuVisible || bIsCraftingMenuVisible)
	{
		return false;
	}

	AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn());
	if (!IsValid(ProtoPlayer) || ProtoPlayer->IsDead())
	{
		return false;
	}

	AProtoPlayerState* ProtoPlayerState = GetPlayerState<AProtoPlayerState>();
	UProtoConditionComponent* ConditionComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetConditionComponent()
		: nullptr;
	if (!IsValid(ConditionComponent))
	{
		return false;
	}

	const int32 ClampedHours = FMath::Clamp(Hours, 1, MaxTimeAdvanceHours);
	if (UWorld* World = GetWorld())
	{
		if (UProtoTimeSubsystem* TimeSubsystem = World->GetSubsystem<UProtoTimeSubsystem>())
		{
			TimeSubsystem->AdvanceTimeHours(static_cast<float>(ClampedHours));
		}
	}

	ConditionComponent->AdvanceTimeHours(static_cast<float>(ClampedHours), bSleeping);
	if (UProtoActiveEffectComponent* ActiveEffectComponent = ProtoPlayerState->GetActiveEffectComponent())
	{
		ActiveEffectComponent->AdvanceActiveEffectsSeconds(static_cast<float>(ClampedHours) * 3600.f);
	}

	return true;
}

void AProtoPlayerController::RestorePlayerHealthToFull()
{
	AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn());
	if (!IsValid(ProtoPlayer) || ProtoPlayer->IsDead())
	{
		return;
	}

	UAbilitySystemComponent* AbilitySystemComponent = ProtoPlayer->GetAbilitySystemComponent();
	const UProtoAttributeSet* AttributeSet = ProtoPlayer->GetAttributeSet();
	if (!IsValid(AbilitySystemComponent) || !IsValid(AttributeSet))
	{
		return;
	}

	AbilitySystemComponent->SetNumericAttributeBase(UProtoAttributeSet::GetHealthAttribute(), AttributeSet->GetMaxHealth());
	ProtoPlayer->RestoreAllBodyPartConditionsToFull();
}

void AProtoPlayerController::TogglePauseMenu()
{
	if (bIsLootMenuVisible)
	{
		HideLootMenu();
		return;
	}

	if (bIsVendorMenuVisible)
	{
		HideVendorMenu();
		return;
	}

	if (bIsConversationMenuVisible)
	{
		HideConversationMenu();
		return;
	}

	if (ShouldBlockInGameActions())
	{
		return;
	}

	if (bIsPauseMenuVisible)
	{
		HidePauseMenu();
	}
	else
	{
		ShowPauseMenu();
	}
}

void AProtoPlayerController::ShowPauseMenu()
{
	if (ShouldBlockInGameActions())
	{
		return;
	}

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}

	if (bIsLootMenuVisible)
	{
		HideLootMenu();
	}

	if (bIsVendorMenuVisible)
	{
		HideVendorMenu();
	}

	if (bIsConversationMenuVisible)
	{
		HideConversationMenu();
	}

	if (!IsValid(PauseMenu))
	{
		CreatePauseMenu();
	}

	if (!IsValid(PauseMenu))
	{
		return;
	}

	UGameplayStatics::SetGamePaused(this, true);
	PauseMenu->SetVisibility(ESlateVisibility::Visible);
	bIsPauseMenuVisible = true;
	HidePlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(true);
	}

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(PauseMenu->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AProtoPlayerController::HidePauseMenu()
{
	if (!IsValid(PauseMenu))
	{
		return;
	}

	PauseMenu->SetVisibility(ESlateVisibility::Collapsed);
	bIsPauseMenuVisible = false;
	UGameplayStatics::SetGamePaused(this, false);
	ShowPlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AProtoPlayerController::HandlePauseMenuCloseRequested()
{
	HidePauseMenu();
}

void AProtoPlayerController::HidePlayerMenu()
{
	if (!IsValid(PlayerMenu))
	{
		return;
	}

	PlayerMenu->SetVisibility(ESlateVisibility::Collapsed);
	bIsPlayerMenuVisible = false;
	ShowPlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AProtoPlayerController::TraceForContactable()
{
	if (!IsValid(GEngine) || !IsValid(GEngine->GameViewport) || !IsValid(GetWorld()))
	{
		return;
	}

	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	const FVector2D ViewportCenter = ViewportSize / 2.f;

	FVector TraceStart;
	FVector Forward;
	if (!UGameplayStatics::DeprojectScreenToWorld(this, ViewportCenter, TraceStart, Forward))
	{
		return;
	}
	
	AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn());
	if (!IsValid(ProtoPlayer))
	{
		return;
	}

	if (CombatTarget.IsValid())
	{
		ThisContactable = nullptr;
		if (IsValid(PlayerDisplay))
		{
			if (LastDisplayedEnemyHealthTarget.Get() != CombatTarget.Get())
			{
				PlayerDisplay->ShowEnemyHealth(CombatTarget.Get());
				LastDisplayedEnemyHealthTarget = CombatTarget.Get();
			}
		}
		ResetDisplayedContactPromptState();
		return;
	}
	
	const double TraceLength = ProtoPlayer->bUsingFirstPersonView ? ContactTraceLengthFirstPerson : ContactTraceLengthThirdPerson;
	const FVector TraceEnd = TraceStart + Forward * TraceLength;
	
	FHitResult Hit;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ProtoContactTrace), false);
	QueryParams.AddIgnoredActor(ProtoPlayer);
	GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ContactTraceChannel, QueryParams);
	
	LastContactable = ThisContactable;
	ThisContactable = nullptr;
	
	if (UProtoContactableComponent* HitContactable = ResolveContactableFromHit(Hit))
	{
		ThisContactable = HitContactable;
	}

	if (!ThisContactable.IsValid() && ContactTraceRadius > 0.f)
	{
		TArray<FHitResult> SweepHits;
		const FCollisionShape SweepShape = FCollisionShape::MakeSphere(ContactTraceRadius);
		GetWorld()->SweepMultiByChannel(
			SweepHits,
			TraceStart,
			TraceEnd,
			FQuat::Identity,
			ContactTraceChannel,
			SweepShape,
			QueryParams);

		for (const FHitResult& SweepHit : SweepHits)
		{
			if (UProtoContactableComponent* SweepContactable = ResolveContactableFromHit(SweepHit))
			{
				ThisContactable = SweepContactable;
				break;
			}
		}
	}

	if (ThisContactable.IsValid())
	{
		if (IsValid(PlayerDisplay))
		{
			const AProtoCharacter* ContactedCharacter = Cast<AProtoCharacter>(ThisContactable->GetOwner());
			const bool bCanStealFromLivingCharacter = CanOpenLivingCharacterLoot(ContactedCharacter);
			const FText ActionText = bCanStealFromLivingCharacter
				? NSLOCTEXT("ProtoPlayerController", "StealContactAction", "E) Steal")
				: ThisContactable->GetActionText();
			const FText DisplayName = ThisContactable->GetDisplayName();
			const FText DetailText = ThisContactable->GetPromptDetailText();
			const FLinearColor ActionColor = bCanStealFromLivingCharacter
				? FLinearColor(1.f, 0.f, 0.f, 1.f)
				: FLinearColor::Transparent;
			const FString ActionString = ActionText.ToString();
			const FString NameString = DisplayName.ToString();
			const FString DetailString = DetailText.ToString();
			const bool bPromptAlreadyCurrent =
				bContactPromptVisible
				&& LastDisplayedContactable.Get() == ThisContactable.Get()
				&& bLastDisplayedContactWasSteal == bCanStealFromLivingCharacter
				&& LastDisplayedContactActionText == ActionString
				&& LastDisplayedContactNameText == NameString
				&& LastDisplayedContactDetailText == DetailString
				&& (bCanStealFromLivingCharacter || LastDisplayedContactActionColor.Equals(ActionColor, 0.001f));

			if (bPromptAlreadyCurrent)
			{
				return;
			}

			if (bCanStealFromLivingCharacter)
			{
				PlayerDisplay->ShowContactPromptWithActionColor(
					ActionText,
					DisplayName,
					DetailText,
					ActionColor);
			}
			else
			{
				PlayerDisplay->ShowContactPrompt(
					ActionText,
					DisplayName,
					DetailText);
			}

			LastDisplayedContactable = ThisContactable;
			LastDisplayedContactActionText = ActionString;
			LastDisplayedContactNameText = NameString;
			LastDisplayedContactDetailText = DetailString;
			LastDisplayedContactActionColor = ActionColor;
			bLastDisplayedContactWasSteal = bCanStealFromLivingCharacter;
			bContactPromptVisible = true;
			LastDisplayedEnemyHealthTarget.Reset();
		}
		return;
	}

	if (IsValid(PlayerDisplay) && bContactPromptVisible)
	{
		PlayerDisplay->HideContactPrompt();
	}
	ResetDisplayedContactPromptState();
}

bool AProtoPlayerController::ContactActor()
{
	if (ShouldBlockInGameActions())
	{
		return false;
	}

	UProtoContactableComponent* FocusedContactable = ThisContactable.Get();
	if (!IsValid(FocusedContactable))
	{
		return false;
	}

	AProtoCharacter* ContactedCharacter = Cast<AProtoCharacter>(FocusedContactable->GetOwner());
	if (IsValid(ContactedCharacter) && ContactedCharacter->IsDead())
	{
		UProtoInventoryComponent* SourceInventory = ContactedCharacter->GetInventoryComponent();
		if (IsValid(SourceInventory) && SourceInventory->HasLoot())
		{
			ShowLootMenu(ContactedCharacter);
			return true;
		}

		UE_LOG(LogTemp, Log, TEXT("Loot menu not opened: %s is dead but has no loot."), *GetNameSafe(ContactedCharacter));
		return false;
	}

	if (IsValid(ContactedCharacter) && CanOpenLivingCharacterLoot(ContactedCharacter))
	{
		UProtoInventoryComponent* SourceInventory = ContactedCharacter->GetInventoryComponent();
		if (IsValid(SourceInventory) && SourceInventory->HasLoot())
		{
			ShowLootMenu(ContactedCharacter);
			return true;
		}
	}

	if (HandleLockedContactable(FocusedContactable))
	{
		return false;
	}

	if (FocusedContactable->GetContactableType() == EProtoContactableType::Container)
	{
		AActor* SourceActor = FocusedContactable->GetOwner();
		if (UProtoAccessComponent* AccessComponent = IsValid(SourceActor)
			? SourceActor->FindComponentByClass<UProtoAccessComponent>()
			: nullptr)
		{
			const FProtoAccessResult AccessResult = AccessComponent->TryAccess(GetPawn());
			if (!AccessResult.bAllowed)
			{
				if (!AccessResult.Message.IsEmpty())
				{
					QueueGameplayPopupMessage(AccessResult.Message);
				}
				return false;
			}
		}

		if (const UProtoVendorComponent* VendorComponent = IsValid(SourceActor)
			? SourceActor->FindComponentByClass<UProtoVendorComponent>()
			: nullptr)
		{
			if (VendorComponent->IsVendorEnabled())
			{
				ShowVendorMenu(SourceActor);
				return true;
			}
		}

		UProtoInventoryComponent* SourceInventory = IsValid(SourceActor)
			? SourceActor->FindComponentByClass<UProtoInventoryComponent>()
			: nullptr;
		if (IsValid(SourceInventory) && SourceInventory->HasLoot())
		{
			ShowLootMenu(SourceActor);
			return true;
		}

		UE_LOG(LogTemp, Log, TEXT("Loot menu not opened: container %s has no loot."), *GetNameSafe(SourceActor));
		return false;
	}

	if (FocusedContactable->GetContactableType() == EProtoContactableType::NonPlayer)
	{
		AActor* SpeakerActor = FocusedContactable->GetOwner();
		UProtoConversationComponent* ConversationComponent = IsValid(SpeakerActor)
			? SpeakerActor->FindComponentByClass<UProtoConversationComponent>()
			: nullptr;
		if (IsValid(ConversationComponent) && ConversationComponent->StartConversation(this))
		{
			return true;
		}
	}

	return FocusedContactable->Contact(GetPawn());
}

void AProtoPlayerController::CreateLootMenu()
{
	if (!LootMenuClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("CreateLootMenu failed: LootMenuClass is not set on %s."), *GetNameSafe(this));
		return;
	}

	LootMenu = CreateWidget<UProtoLootMenu>(this, LootMenuClass);
	if (IsValid(LootMenu))
	{
		LootMenu->AddToViewport(25);
		LootMenu->OnCloseRequested.AddUniqueDynamic(this, &ThisClass::HandleLootMenuCloseRequested);
		LootMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AProtoPlayerController::CreateVendorMenu()
{
	if (!VendorMenuClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("CreateVendorMenu skipped: VendorMenuClass is not set on %s."), *GetNameSafe(this));
		return;
	}

	VendorMenu = CreateWidget<UProtoVendorMenu>(this, VendorMenuClass);
	if (IsValid(VendorMenu))
	{
		VendorMenu->AddToViewport(25);
		VendorMenu->OnCloseRequested.AddUniqueDynamic(this, &ThisClass::HandleVendorMenuCloseRequested);
		VendorMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AProtoPlayerController::CreateConversationMenu()
{
	if (!ConversationMenuClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("CreateConversationMenu skipped: ConversationMenuClass is not set on %s."), *GetNameSafe(this));
		return;
	}

	ConversationMenu = CreateWidget<UProtoConversationMenu>(this, ConversationMenuClass);
	if (IsValid(ConversationMenu))
	{
		ConversationMenu->AddToViewport(25);
		ConversationMenu->OnConversationClosed.AddUniqueDynamic(this, &ThisClass::HandleConversationMenuClosed);
		ConversationMenu->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AProtoPlayerController::ShowLootMenu(AActor* LootSource)
{
	if (!IsValid(LootSource))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowLootMenu failed: invalid loot source."));
		return;
	}

	if (const AProtoCharacter* CharacterLootSource = Cast<AProtoCharacter>(LootSource))
	{
		if (!CharacterLootSource->IsDead() && !CanOpenLivingCharacterLoot(CharacterLootSource))
		{
			UE_LOG(LogTemp, Warning, TEXT("ShowLootMenu failed: living character loot source %s cannot be looted right now."), *GetNameSafe(LootSource));
			return;
		}
	}

	UProtoInventoryComponent* SourceInventory = LootSource->FindComponentByClass<UProtoInventoryComponent>();
	if (!IsValid(SourceInventory) || !SourceInventory->HasLoot())
	{
		UE_LOG(LogTemp, Log, TEXT("ShowLootMenu failed: %s has no loot inventory contents."), *GetNameSafe(LootSource));
		return;
	}

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}

	if (bIsPauseMenuVisible)
	{
		HidePauseMenu();
	}

	if (bIsVendorMenuVisible)
	{
		HideVendorMenu();
	}

	if (bIsConversationMenuVisible)
	{
		HideConversationMenu();
	}

	if (!IsValid(LootMenu))
	{
		CreateLootMenu();
	}

	if (!IsValid(LootMenu))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowLootMenu failed: LootMenu widget could not be created."));
		return;
	}

	LootMenu->SetLootContext(LootSource, Cast<AProtoCharacter>(GetPawn()));
	LootMenu->SetVisibility(ESlateVisibility::Visible);
	bIsLootMenuVisible = true;
	HidePlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(true);
	}

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(LootMenu->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);

	UE_LOG(LogTemp, Log, TEXT("Loot menu opened for %s."), *GetNameSafe(LootSource));
}

void AProtoPlayerController::HideLootMenu()
{
	if (!IsValid(LootMenu))
	{
		return;
	}

	LootMenu->SetVisibility(ESlateVisibility::Collapsed);
	bIsLootMenuVisible = false;
	ShowPlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AProtoPlayerController::HandleLootMenuCloseRequested()
{
	HideLootMenu();
}

void AProtoPlayerController::ShowVendorMenu(AActor* InVendorActor)
{
	if (!IsValid(InVendorActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowVendorMenu failed: invalid vendor actor."));
		return;
	}

	UProtoVendorComponent* VendorComponent = InVendorActor->FindComponentByClass<UProtoVendorComponent>();
	if (!IsValid(VendorComponent) || !VendorComponent->IsVendorEnabled())
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowVendorMenu failed: %s has no enabled vendor component."), *GetNameSafe(InVendorActor));
		return;
	}

	UProtoInventoryComponent* VendorInventory = InVendorActor->FindComponentByClass<UProtoInventoryComponent>();
	if (!IsValid(VendorInventory))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowVendorMenu failed: %s has no inventory component."), *GetNameSafe(InVendorActor));
		return;
	}

	VendorComponent->RestockVendor(false);

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}

	if (bIsPauseMenuVisible)
	{
		HidePauseMenu();
	}

	if (bIsLootMenuVisible)
	{
		HideLootMenu();
	}

	if (bIsConversationMenuVisible)
	{
		if (IsValid(ConversationMenu))
		{
			ConversationMenu->SetVisibility(ESlateVisibility::Collapsed);
		}
		bIsConversationMenuVisible = false;
		bResumeConversationAfterVendor = true;
	}
	else
	{
		bResumeConversationAfterVendor = false;
	}

	if (!IsValid(VendorMenu))
	{
		CreateVendorMenu();
	}

	if (!IsValid(VendorMenu))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowVendorMenu failed: VendorMenu widget could not be created."));
		if (bResumeConversationAfterVendor && IsValid(ConversationMenu))
		{
			bResumeConversationAfterVendor = false;
			ConversationMenu->SetVisibility(ESlateVisibility::Visible);
			bIsConversationMenuVisible = true;
		}
		return;
	}

	VendorMenu->SetVendorContext(InVendorActor, Cast<AProtoCharacter>(GetPawn()));
	VendorMenu->SetVisibility(ESlateVisibility::Visible);
	bIsVendorMenuVisible = true;
	HidePlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(true);
	}

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(VendorMenu->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);

	UE_LOG(LogTemp, Log, TEXT("Vendor menu opened for %s."), *GetNameSafe(InVendorActor));
}

void AProtoPlayerController::HideVendorMenu()
{
	if (!IsValid(VendorMenu))
	{
		return;
	}

	VendorMenu->SetVisibility(ESlateVisibility::Collapsed);
	bIsVendorMenuVisible = false;

	if (bResumeConversationAfterVendor && IsValid(ConversationMenu))
	{
		bResumeConversationAfterVendor = false;
		ConversationMenu->SetVisibility(ESlateVisibility::Visible);
		ConversationMenu->ResumeConversationAfterVendor();
		bIsConversationMenuVisible = true;

		FInputModeGameAndUI InputMode;
		InputMode.SetWidgetToFocus(ConversationMenu->TakeWidget());
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		InputMode.SetHideCursorDuringCapture(false);
		SetInputMode(InputMode);
		bShowMouseCursor = true;
		return;
	}

	bResumeConversationAfterVendor = false;
	ShowPlayerDisplay();

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AProtoPlayerController::HandleVendorMenuCloseRequested()
{
	HideVendorMenu();
}

void AProtoPlayerController::ShowConversationMenu(AActor* SpeakerActor)
{
	if (!IsValid(SpeakerActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowConversationMenu failed: invalid speaker actor."));
		return;
	}

	UProtoConversationComponent* ConversationComponent = SpeakerActor->FindComponentByClass<UProtoConversationComponent>();
	if (!IsValid(ConversationComponent) || !ConversationComponent->CanStartConversation())
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowConversationMenu failed: %s has no usable conversation component."), *GetNameSafe(SpeakerActor));
		return;
	}

	UProtoConversationData* ConversationData = ConversationComponent->GetConversationData();
	if (!IsValid(ConversationData))
	{
		return;
	}

	if (bIsPlayerMenuVisible)
	{
		HidePlayerMenu();
	}

	if (bIsPauseMenuVisible)
	{
		HidePauseMenu();
	}

	if (bIsLootMenuVisible)
	{
		HideLootMenu();
	}

	if (bIsVendorMenuVisible)
	{
		HideVendorMenu();
	}

	if (!IsValid(ConversationMenu))
	{
		CreateConversationMenu();
	}

	if (!IsValid(ConversationMenu))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowConversationMenu failed: ConversationMenu widget could not be created."));
		return;
	}

	ConversationMenu->StartConversation(SpeakerActor, ConversationData);
	ConversationMenu->SetVisibility(ESlateVisibility::Visible);
	bIsConversationMenuVisible = true;
	ConversationSpeakerActor = SpeakerActor;
	if (APawn* SpeakerPawn = Cast<APawn>(SpeakerActor))
	{
		if (AProtoNonPlayerController* NonPlayerController = Cast<AProtoNonPlayerController>(SpeakerPawn->GetController()))
		{
			NonPlayerController->SetBehaviorBrainPaused(true);
		}
	}
	PreConversationControlRotation = GetControlRotation();
	bHasPreConversationControlRotation = true;
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->SetCoreGameplayWidgetsHiddenForConversation(true);
	}

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetGameplayInputBlocked(true);
		ProtoPlayer->SetConversationCameraActive(true);
	}

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(ConversationMenu->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);

	UE_LOG(LogTemp, Log, TEXT("Conversation menu opened for %s."), *GetNameSafe(SpeakerActor));
}

void AProtoPlayerController::HideConversationMenu()
{
	if (!IsValid(ConversationMenu))
	{
		return;
	}

	ConversationMenu->SetVisibility(ESlateVisibility::Collapsed);
	bIsConversationMenuVisible = false;
	if (APawn* SpeakerPawn = Cast<APawn>(ConversationSpeakerActor.Get()))
	{
		if (AProtoNonPlayerController* NonPlayerController = Cast<AProtoNonPlayerController>(SpeakerPawn->GetController()))
		{
			NonPlayerController->SetBehaviorBrainPaused(false);
		}
	}
	ConversationSpeakerActor = nullptr;
	ShowPlayerDisplay();
	if (IsValid(PlayerDisplay))
	{
		PlayerDisplay->SetCoreGameplayWidgetsHiddenForConversation(false);
	}

	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn()))
	{
		ProtoPlayer->SetConversationCameraActive(false);
		ProtoPlayer->SetGameplayInputBlocked(false);
	}

	if (bHasPreConversationControlRotation)
	{
		SetControlRotation(PreConversationControlRotation);
		bHasPreConversationControlRotation = false;
	}

	ResetIgnoreMoveInput();
	ResetIgnoreLookInput();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AProtoPlayerController::HandleConversationMenuClosed()
{
	HideConversationMenu();
}

void AProtoPlayerController::UpdateConversationSpeakerFacing(float DeltaSeconds)
{
	AActor* SpeakerActor = ConversationSpeakerActor.Get();
	AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(GetPawn());
	if (!IsValid(SpeakerActor) || !IsValid(ProtoPlayer) || !IsValid(ProtoPlayer->GetConversationCamera()))
	{
		return;
	}

	const FVector SpeakerLocation = SpeakerActor->GetActorLocation();
	const FVector ConversationTargetLocation = SpeakerLocation + FVector(0.f, 0.f, ConversationCameraTargetHeight);
	UProtoPlayerCameraComponent* ConversationCamera = ProtoPlayer->GetConversationCamera();
	const FVector CameraLocation = ConversationCamera->GetComponentLocation();

	if ((ConversationTargetLocation - CameraLocation).IsNearlyZero())
	{
		return;
	}

	const FRotator DesiredCameraRotation = (ConversationTargetLocation - CameraLocation).Rotation();
	const FRotator CurrentControlRotation = GetControlRotation();
	const FRotator NewCameraRotation = ConversationCameraLookAtRate <= 0.f
		? DesiredCameraRotation
		: FMath::RInterpConstantTo(CurrentControlRotation, DesiredCameraRotation, DeltaSeconds, ConversationCameraLookAtRate);
	SetControlRotation(NewCameraRotation);

	FVector DirectionToCamera = CameraLocation - SpeakerLocation;
	DirectionToCamera.Z = 0.f;

	if (DirectionToCamera.IsNearlyZero())
	{
		return;
	}

	const FRotator TargetRotation = DirectionToCamera.Rotation();
	const FRotator CurrentRotation = SpeakerActor->GetActorRotation();
	const FRotator TargetYawRotation(0.f, TargetRotation.Yaw, 0.f);
	const FRotator CurrentYawRotation(0.f, CurrentRotation.Yaw, 0.f);
	const FRotator NewRotation = ConversationSpeakerTurnRate <= 0.f
		? TargetYawRotation
		: FMath::RInterpConstantTo(CurrentYawRotation, TargetYawRotation, DeltaSeconds, ConversationSpeakerTurnRate);

	SpeakerActor->SetActorRotation(FRotator(CurrentRotation.Pitch, NewRotation.Yaw, CurrentRotation.Roll));
}
