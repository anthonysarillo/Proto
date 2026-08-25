// Sarillo Creative Co.

#include "UI/ProtoCharacterCreationMenu.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "Characters/Player/Components/ProtoAppearanceComponent.h"
#include "Data/Appearance/ProtoAppearanceData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Kismet/GameplayStatics.h"
#include "UI/CharacterCreation/ProtoCharacterCreationTalentEntry.h"
#include "UI/Popups/ProtoConfirmationPopup.h"
#include "World/CharacterCreation/ProtoCharacterCreationPreviewActor.h"

void UProtoCharacterCreationMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(WidgetTree))
	{
		WidgetTree->ForEachWidget([](UWidget* Widget)
		{
			if (UButton* Button = Cast<UButton>(Widget))
			{
				Button->IsFocusable = false;
			}
		});
	}

	if (IsValid(MaleButton)) { MaleButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMaleClicked); }
	if (IsValid(CharacterNameTextBox)) { CharacterNameTextBox->OnTextChanged.AddUniqueDynamic(this, &ThisClass::HandleCharacterNameChanged); }
	if (IsValid(FemaleButton)) { FemaleButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleFemaleClicked); }
	if (IsValid(AfricanAmericanRaceButton)) { AfricanAmericanRaceButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAfricanAmericanRaceClicked); }
	if (IsValid(AsianRaceButton)) { AsianRaceButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAsianRaceClicked); }
	if (IsValid(CaucasianRaceButton)) { CaucasianRaceButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCaucasianRaceClicked); }
	if (IsValid(HispanicRaceButton)) { HispanicRaceButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHispanicRaceClicked); }
	if (IsValid(ConfirmIdentityButton)) { ConfirmIdentityButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmIdentityClicked); }

	if (IsValid(HeartPlusButton)) { HeartPlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHeartPlusClicked); }
	if (IsValid(HeartMinusButton)) { HeartMinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHeartMinusClicked); }
	if (IsValid(UtilityPlusButton)) { UtilityPlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleUtilityPlusClicked); }
	if (IsValid(UtilityMinusButton)) { UtilityMinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleUtilityMinusClicked); }
	if (IsValid(MusclePlusButton)) { MusclePlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMusclePlusClicked); }
	if (IsValid(MuscleMinusButton)) { MuscleMinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMuscleMinusClicked); }
	if (IsValid(AcumenPlusButton)) { AcumenPlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAcumenPlusClicked); }
	if (IsValid(AcumenMinusButton)) { AcumenMinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAcumenMinusClicked); }
	if (IsValid(NervePlusButton)) { NervePlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleNervePlusClicked); }
	if (IsValid(NerveMinusButton)) { NerveMinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleNerveMinusClicked); }
	if (IsValid(ConfirmHumanButton)) { ConfirmHumanButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmHumanClicked); }
	if (IsValid(ConfirmTagTalentsButton)) { ConfirmTagTalentsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmTagTalentsClicked); }
}

void UProtoCharacterCreationMenu::NativeConstruct()
{
	Super::NativeConstruct();
	ResetCreationState();
}

void UProtoCharacterCreationMenu::OpenCharacterCreation(FName NewGameMapName)
{
	PendingNewGameMapName = NewGameMapName;
	ResetCreationState();
	SetVisibility(ESlateVisibility::Visible);
}

void UProtoCharacterCreationMenu::HandleCharacterNameChanged(const FText& NewText)
{
	RefreshIdentityState();
	RefreshAppearancePreview();
}

void UProtoCharacterCreationMenu::HandleMaleClicked()
{
	SelectedSex = EProtoCharacterSex::Male;
	RefreshIdentityState();
	RefreshAppearancePreview();
}

void UProtoCharacterCreationMenu::HandleFemaleClicked()
{
	SelectedSex = EProtoCharacterSex::Female;
	RefreshIdentityState();
	RefreshAppearancePreview();
}

void UProtoCharacterCreationMenu::HandleAfricanAmericanRaceClicked()
{
	SelectedRace = EProtoCharacterRace::AfricanAmerican;
	RefreshIdentityState();
	RefreshAppearancePreview();
}

void UProtoCharacterCreationMenu::HandleAsianRaceClicked()
{
	SelectedRace = EProtoCharacterRace::Asian;
	RefreshIdentityState();
	RefreshAppearancePreview();
}

void UProtoCharacterCreationMenu::HandleCaucasianRaceClicked()
{
	SelectedRace = EProtoCharacterRace::Caucasian;
	RefreshIdentityState();
	RefreshAppearancePreview();
}

void UProtoCharacterCreationMenu::HandleHispanicRaceClicked()
{
	SelectedRace = EProtoCharacterRace::Hispanic;
	RefreshIdentityState();
	RefreshAppearancePreview();
}

void UProtoCharacterCreationMenu::HandleConfirmIdentityClicked()
{
	ShowPage(HumanPage);
}

void UProtoCharacterCreationMenu::HandleHeartPlusClicked()
{
	ChangeHumanValue(EProtoHumanAttribute::Heart, 1);
}

void UProtoCharacterCreationMenu::HandleHeartMinusClicked()
{
	ChangeHumanValue(EProtoHumanAttribute::Heart, -1);
}

void UProtoCharacterCreationMenu::HandleUtilityPlusClicked()
{
	ChangeHumanValue(EProtoHumanAttribute::Utility, 1);
}

void UProtoCharacterCreationMenu::HandleUtilityMinusClicked()
{
	ChangeHumanValue(EProtoHumanAttribute::Utility, -1);
}

void UProtoCharacterCreationMenu::HandleMusclePlusClicked()
{
	ChangeHumanValue(EProtoHumanAttribute::Muscle, 1);
}

void UProtoCharacterCreationMenu::HandleMuscleMinusClicked()
{
	ChangeHumanValue(EProtoHumanAttribute::Muscle, -1);
}

void UProtoCharacterCreationMenu::HandleAcumenPlusClicked()
{
	ChangeHumanValue(EProtoHumanAttribute::Acumen, 1);
}

void UProtoCharacterCreationMenu::HandleAcumenMinusClicked()
{
	ChangeHumanValue(EProtoHumanAttribute::Acumen, -1);
}

void UProtoCharacterCreationMenu::HandleNervePlusClicked()
{
	ChangeHumanValue(EProtoHumanAttribute::Nerve, 1);
}

void UProtoCharacterCreationMenu::HandleNerveMinusClicked()
{
	ChangeHumanValue(EProtoHumanAttribute::Nerve, -1);
}

void UProtoCharacterCreationMenu::HandleConfirmHumanClicked()
{
	ShowPage(TagTalentsPage);
	RefreshTagTalentState();
}

void UProtoCharacterCreationMenu::HandleTagTalentClicked(UProtoTalentData* TalentData)
{
	if (!IsValid(TalentData))
	{
		return;
	}

	if (SelectedTagTalents.Contains(TalentData))
	{
		SelectedTagTalents.Remove(TalentData);
	}
	else if (SelectedTagTalents.Num() < RequiredTaggedTalents)
	{
		SelectedTagTalents.Add(TalentData);
	}

	RefreshTagTalentState();
}

void UProtoCharacterCreationMenu::HandleConfirmTagTalentsClicked()
{
	if (!ConfirmationPopupClass)
	{
		HandleFinalConfirmationAccepted();
		return;
	}

	UProtoConfirmationPopup* ConfirmationPopup = CreateWidget<UProtoConfirmationPopup>(GetOwningPlayer(), ConfirmationPopupClass);
	if (!IsValid(ConfirmationPopup))
	{
		return;
	}

	ConfirmationPopup->ConfigurePopup(FinalConfirmationMessage, ConfirmText, CancelText);
	ConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleFinalConfirmationAccepted);
	ConfirmationPopup->AddToViewport(100);
}

void UProtoCharacterCreationMenu::HandleFinalConfirmationAccepted()
{
	if (UProtoCharacterCreationSubsystem* CharacterCreationSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoCharacterCreationSubsystem>()
		: nullptr)
	{
		CharacterCreationSubsystem->SetPendingCharacterCreationData(MakeCreationData());
	}

	if (PendingNewGameMapName != NAME_None)
	{
		UGameplayStatics::OpenLevel(this, PendingNewGameMapName);
	}
}

void UProtoCharacterCreationMenu::ResetCreationState()
{
	SelectedSex = EProtoCharacterSex::None;
	SelectedRace = EProtoCharacterRace::None;
	SelectedTagTalents.Reset();

	HumanValues.Reset();
	HumanValues.Add(EProtoHumanAttribute::Heart, StartingHumanValue);
	HumanValues.Add(EProtoHumanAttribute::Utility, StartingHumanValue);
	HumanValues.Add(EProtoHumanAttribute::Muscle, StartingHumanValue);
	HumanValues.Add(EProtoHumanAttribute::Acumen, StartingHumanValue);
	HumanValues.Add(EProtoHumanAttribute::Nerve, StartingHumanValue);

	ShowPage(IdentityPage);
	RefreshIdentityState();
	RefreshHumanState();
	RefreshTagTalentState();
	RefreshAppearancePreview();
}

void UProtoCharacterCreationMenu::ShowPage(UWidget* PageWidget)
{
	if (IsValid(CharacterCreationSwitcher) && IsValid(PageWidget))
	{
		CharacterCreationSwitcher->SetActiveWidget(PageWidget);
	}
}

void UProtoCharacterCreationMenu::RefreshIdentityState()
{
	if (IsValid(MaleButton)) { MaleButton->SetIsEnabled(SelectedSex != EProtoCharacterSex::Male); }
	if (IsValid(FemaleButton)) { FemaleButton->SetIsEnabled(SelectedSex != EProtoCharacterSex::Female); }
	if (IsValid(AfricanAmericanRaceButton)) { AfricanAmericanRaceButton->SetIsEnabled(SelectedRace != EProtoCharacterRace::AfricanAmerican); }
	if (IsValid(AsianRaceButton)) { AsianRaceButton->SetIsEnabled(SelectedRace != EProtoCharacterRace::Asian); }
	if (IsValid(CaucasianRaceButton)) { CaucasianRaceButton->SetIsEnabled(SelectedRace != EProtoCharacterRace::Caucasian); }
	if (IsValid(HispanicRaceButton)) { HispanicRaceButton->SetIsEnabled(SelectedRace != EProtoCharacterRace::Hispanic); }

	const FString CharacterName = IsValid(CharacterNameTextBox) ? CharacterNameTextBox->GetText().ToString().TrimStartAndEnd() : FString();
	if (IsValid(ConfirmIdentityButton))
	{
		ConfirmIdentityButton->SetIsEnabled(!CharacterName.IsEmpty() && SelectedSex != EProtoCharacterSex::None && SelectedRace != EProtoCharacterRace::None);
	}
}

void UProtoCharacterCreationMenu::RefreshHumanState()
{
	if (IsValid(HumanPointsText))
	{
		HumanPointsText->SetText(FText::Format(
			NSLOCTEXT("ProtoCharacterCreationMenu", "HumanPointsFormat", "Human Points: {0}"),
			FText::AsNumber(GetRemainingHumanPoints())));
	}

	auto RefreshValue = [](UTextBlock* ValueText, int32 Value)
	{
		if (IsValid(ValueText))
		{
			ValueText->SetText(FText::AsNumber(Value));
		}
	};

	RefreshValue(HeartValueText, GetHumanValue(EProtoHumanAttribute::Heart));
	RefreshValue(UtilityValueText, GetHumanValue(EProtoHumanAttribute::Utility));
	RefreshValue(MuscleValueText, GetHumanValue(EProtoHumanAttribute::Muscle));
	RefreshValue(AcumenValueText, GetHumanValue(EProtoHumanAttribute::Acumen));
	RefreshValue(NerveValueText, GetHumanValue(EProtoHumanAttribute::Nerve));

	const bool bCanAdd = GetRemainingHumanPoints() > 0;
	auto RefreshButtons = [this, bCanAdd](UButton* PlusButton, UButton* MinusButton, EProtoHumanAttribute HumanAttribute)
	{
		const int32 Value = GetHumanValue(HumanAttribute);
		if (IsValid(PlusButton)) { PlusButton->SetIsEnabled(bCanAdd && Value < MaxHumanValue); }
		if (IsValid(MinusButton)) { MinusButton->SetIsEnabled(Value > MinHumanValue); }
	};

	RefreshButtons(HeartPlusButton, HeartMinusButton, EProtoHumanAttribute::Heart);
	RefreshButtons(UtilityPlusButton, UtilityMinusButton, EProtoHumanAttribute::Utility);
	RefreshButtons(MusclePlusButton, MuscleMinusButton, EProtoHumanAttribute::Muscle);
	RefreshButtons(AcumenPlusButton, AcumenMinusButton, EProtoHumanAttribute::Acumen);
	RefreshButtons(NervePlusButton, NerveMinusButton, EProtoHumanAttribute::Nerve);

	if (IsValid(ConfirmHumanButton))
	{
		ConfirmHumanButton->SetIsEnabled(GetRemainingHumanPoints() == 0);
	}
}

void UProtoCharacterCreationMenu::RefreshTagTalentState()
{
	if (IsValid(TaggedTalentsText))
	{
		TaggedTalentsText->SetText(FText::Format(
			NSLOCTEXT("ProtoCharacterCreationMenu", "TaggedTalentsFormat", "Tagged Talents: {0}/{1}"),
			FText::AsNumber(SelectedTagTalents.Num()),
			FText::AsNumber(RequiredTaggedTalents)));
	}

	if (IsValid(TagTalentsScrollBox))
	{
		TagTalentsScrollBox->ClearChildren();

		for (UProtoTalentData* TalentData : AvailableTalents)
		{
			if (!IsValid(TalentData) || !TagTalentEntryClass)
			{
				continue;
			}

			UProtoCharacterCreationTalentEntry* TalentEntry = CreateWidget<UProtoCharacterCreationTalentEntry>(GetOwningPlayer(), TagTalentEntryClass);
			if (!IsValid(TalentEntry))
			{
				continue;
			}

			TalentEntry->SetTalentEntry(TalentData, SelectedTagTalents.Contains(TalentData));
			TalentEntry->OnTalentEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleTagTalentClicked);

			if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(TagTalentsScrollBox->AddChild(TalentEntry)))
			{
				EntrySlot->SetPadding(TagTalentEntryPadding);
			}
		}
	}

	if (IsValid(ConfirmTagTalentsButton))
	{
		ConfirmTagTalentsButton->SetIsEnabled(SelectedTagTalents.Num() == RequiredTaggedTalents);
	}
}

void UProtoCharacterCreationMenu::RefreshAppearancePreview()
{
	if (SelectedSex == EProtoCharacterSex::None || SelectedRace == EProtoCharacterRace::None)
	{
		return;
	}

	AProtoCharacterCreationPreviewActor* CharacterPreviewActor = ResolvePreviewActor();
	if (!IsValid(CharacterPreviewActor))
	{
		return;
	}

	if (UProtoAppearanceData* SelectedAppearanceData = ResolveSelectedAppearanceData())
	{
		UE_LOG(LogTemp, Log, TEXT("Character creation preview using appearance data: %s."), *GetNameSafe(SelectedAppearanceData));
		if (UProtoAppearanceComponent* AppearanceComponent = CharacterPreviewActor->GetAppearanceComponent())
		{
			AppearanceComponent->SetAppearanceData(SelectedAppearanceData);
		}
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("Character creation preview missing appearance data for selected sex/race. Sex=%d Race=%d."),
		static_cast<int32>(SelectedSex),
		static_cast<int32>(SelectedRace));
}

AProtoCharacterCreationPreviewActor* UProtoCharacterCreationMenu::ResolvePreviewActor()
{
	if (IsValid(PreviewActor))
	{
		return PreviewActor;
	}

	UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return nullptr;
	}

	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClassWithTag(World, AProtoCharacterCreationPreviewActor::StaticClass(), PreviewActorTag, FoundActors);
	if (FoundActors.Num() > 0)
	{
		PreviewActor = Cast<AProtoCharacterCreationPreviewActor>(FoundActors[0]);
	}

	return PreviewActor;
}

UProtoAppearanceData* UProtoCharacterCreationMenu::ResolveSelectedAppearanceData() const
{
	if (SelectedSex == EProtoCharacterSex::Male)
	{
		switch (SelectedRace)
		{
		case EProtoCharacterRace::AfricanAmerican:
			return MaleAfricanAmericanAppearanceData;
		case EProtoCharacterRace::Asian:
			return MaleAsianAppearanceData;
		case EProtoCharacterRace::Caucasian:
			return MaleCaucasianAppearanceData;
		case EProtoCharacterRace::Hispanic:
			return MaleHispanicAppearanceData;
		case EProtoCharacterRace::None:
		default:
			return nullptr;
		}
	}

	if (SelectedSex == EProtoCharacterSex::Female)
	{
		switch (SelectedRace)
		{
		case EProtoCharacterRace::AfricanAmerican:
			return FemaleAfricanAmericanAppearanceData;
		case EProtoCharacterRace::Asian:
			return FemaleAsianAppearanceData;
		case EProtoCharacterRace::Caucasian:
			return FemaleCaucasianAppearanceData;
		case EProtoCharacterRace::Hispanic:
			return FemaleHispanicAppearanceData;
		case EProtoCharacterRace::None:
		default:
			return nullptr;
		}
	}

	return nullptr;
}

void UProtoCharacterCreationMenu::ChangeHumanValue(EProtoHumanAttribute HumanAttribute, int32 Delta)
{
	const int32 CurrentValue = GetHumanValue(HumanAttribute);
	if (Delta > 0 && GetRemainingHumanPoints() <= 0)
	{
		return;
	}

	const int32 NewValue = FMath::Clamp(CurrentValue + Delta, MinHumanValue, MaxHumanValue);
	HumanValues.FindOrAdd(HumanAttribute) = NewValue;
	RefreshHumanState();
}

int32 UProtoCharacterCreationMenu::GetHumanValue(EProtoHumanAttribute HumanAttribute) const
{
	const int32* Value = HumanValues.Find(HumanAttribute);
	return Value ? *Value : StartingHumanValue;
}

int32 UProtoCharacterCreationMenu::GetTotalHumanBudget() const
{
	return (StartingHumanValue * 5) + BonusHumanPoints;
}

int32 UProtoCharacterCreationMenu::GetSpentHumanPoints() const
{
	return GetHumanValue(EProtoHumanAttribute::Heart)
		+ GetHumanValue(EProtoHumanAttribute::Utility)
		+ GetHumanValue(EProtoHumanAttribute::Muscle)
		+ GetHumanValue(EProtoHumanAttribute::Acumen)
		+ GetHumanValue(EProtoHumanAttribute::Nerve);
}

int32 UProtoCharacterCreationMenu::GetRemainingHumanPoints() const
{
	return FMath::Max(0, GetTotalHumanBudget() - GetSpentHumanPoints());
}

FProtoSavedHumanState UProtoCharacterCreationMenu::MakeHumanState() const
{
	FProtoSavedHumanState HumanState;
	HumanState.Heart.BaseValue = GetHumanValue(EProtoHumanAttribute::Heart);
	HumanState.Utility.BaseValue = GetHumanValue(EProtoHumanAttribute::Utility);
	HumanState.Muscle.BaseValue = GetHumanValue(EProtoHumanAttribute::Muscle);
	HumanState.Acumen.BaseValue = GetHumanValue(EProtoHumanAttribute::Acumen);
	HumanState.Nerve.BaseValue = GetHumanValue(EProtoHumanAttribute::Nerve);
	return HumanState;
}

FProtoCharacterCreationData UProtoCharacterCreationMenu::MakeCreationData() const
{
	FProtoCharacterCreationData CharacterCreationData;
	CharacterCreationData.CharacterName = IsValid(CharacterNameTextBox) ? CharacterNameTextBox->GetText().ToString().TrimStartAndEnd() : TEXT("Player");
	CharacterCreationData.Sex = SelectedSex;
	CharacterCreationData.Race = SelectedRace;
	CharacterCreationData.AppearanceData = ResolveSelectedAppearanceData();
	CharacterCreationData.HumanState = MakeHumanState();
	CharacterCreationData.CharacterId = UProtoCharacterCreationSubsystem::BuildCharacterIdFromName(CharacterCreationData.CharacterName);

	for (UProtoTalentData* TalentData : SelectedTagTalents)
	{
		if (IsValid(TalentData))
		{
			CharacterCreationData.TaggedTalents.Add(TalentData);
		}
	}

	return CharacterCreationData;
}
