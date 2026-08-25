// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoAppearanceComponent.h"

#include "Components/SkeletalMeshComponent.h"
#include "Data/Appearance/ProtoAppearanceData.h"
#include "GameFramework/Character.h"
#include "Materials/MaterialInstanceDynamic.h"

UProtoAppearanceComponent::UProtoAppearanceComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoAppearanceComponent::BeginPlay()
{
	Super::BeginPlay();

	if (bApplyAppearanceOnBeginPlay)
	{
		if (IsValid(DefaultAppearanceData) && !IsValid(AppearanceData))
		{
			SetAppearanceData(DefaultAppearanceData);
			return;
		}

		ApplyCurrentAppearance();
	}
}

void UProtoAppearanceComponent::ApplyCharacterCreationData(const FProtoCharacterCreationData& CharacterCreationData)
{
	if (UProtoAppearanceData* CharacterAppearanceData = CharacterCreationData.AppearanceData.LoadSynchronous())
	{
		SetAppearanceData(CharacterAppearanceData);
		return;
	}

	SetAppearance(CharacterCreationData.Sex, CharacterCreationData.Race);
}

void UProtoAppearanceComponent::SetAppearance(EProtoCharacterSex NewSex, EProtoCharacterRace NewRace)
{
	AppearanceData = nullptr;
	Sex = NewSex;
	Race = NewRace;
	ApplyCurrentAppearance();
}

void UProtoAppearanceComponent::SetAppearanceData(UProtoAppearanceData* NewAppearanceData)
{
	AppearanceData = NewAppearanceData;
	if (IsValid(AppearanceData))
	{
		Sex = AppearanceData->Sex;
		Race = AppearanceData->Race;
		FaceId = AppearanceData->FaceId;
		HairId = AppearanceData->HairId;
		HairColor = AppearanceData->HairColor;

		UE_LOG(LogTemp, Log, TEXT("Appearance applied from data: %s Sex=%d Race=%d Mesh=%s SkinMaterial=%s SkinColor=%s."),
			*GetNameSafe(AppearanceData),
			static_cast<int32>(Sex),
			static_cast<int32>(Race),
			*GetNameSafe(AppearanceData->CharacterMesh),
			*GetNameSafe(AppearanceData->SkinMaterial),
			*AppearanceData->SkinColor.ToString());
	}

	ApplyCurrentAppearance();
}

void UProtoAppearanceComponent::SetSex(EProtoCharacterSex NewSex)
{
	AppearanceData = nullptr;
	Sex = NewSex;
	ApplyCurrentAppearance();
}

void UProtoAppearanceComponent::SetRace(EProtoCharacterRace NewRace)
{
	AppearanceData = nullptr;
	Race = NewRace;
	ApplySkinColor();
}

void UProtoAppearanceComponent::SetFaceId(FName NewFaceId)
{
	FaceId = NewFaceId;
}

void UProtoAppearanceComponent::SetHairId(FName NewHairId)
{
	HairId = NewHairId;
}

void UProtoAppearanceComponent::SetHairColor(FLinearColor NewHairColor)
{
	HairColor = NewHairColor;
}

FProtoSavedAppearanceState UProtoAppearanceComponent::MakeSaveData() const
{
	FProtoSavedAppearanceState SaveData;
	SaveData.Sex = Sex;
	SaveData.Race = Race;
	SaveData.AppearanceData = AppearanceData;
	SaveData.FaceId = FaceId;
	SaveData.HairId = HairId;
	SaveData.HairColor = HairColor;
	return SaveData;
}

void UProtoAppearanceComponent::ApplySaveData(const FProtoSavedAppearanceState& SaveData)
{
	Sex = SaveData.Sex;
	Race = SaveData.Race;
	AppearanceData = SaveData.AppearanceData.LoadSynchronous();
	FaceId = SaveData.FaceId;
	HairId = SaveData.HairId;
	HairColor = SaveData.HairColor;
	ApplyCurrentAppearance();
}

void UProtoAppearanceComponent::ApplyCurrentAppearance()
{
	USkeletalMeshComponent* OwnerMesh = GetOwnerMesh();
	if (!IsValid(OwnerMesh))
	{
		return;
	}

	if (USkeletalMesh* SelectedMesh = GetCurrentMesh())
	{
		if (OwnerMesh->GetSkeletalMeshAsset() != SelectedMesh)
		{
			OwnerMesh->SetSkeletalMesh(SelectedMesh);
		}
	}

	ApplySkinColor();
}

USkeletalMeshComponent* UProtoAppearanceComponent::GetOwnerMesh() const
{
	const ACharacter* CharacterOwner = Cast<ACharacter>(GetOwner());
	if (IsValid(CharacterOwner))
	{
		return CharacterOwner->GetMesh();
	}

	return IsValid(GetOwner()) ? GetOwner()->FindComponentByClass<USkeletalMeshComponent>() : nullptr;
}

USkeletalMesh* UProtoAppearanceComponent::GetMeshForSex(EProtoCharacterSex RequestedSex) const
{
	switch (RequestedSex)
	{
	case EProtoCharacterSex::Male:
		return MaleMesh;
	case EProtoCharacterSex::Female:
		return FemaleMesh;
	case EProtoCharacterSex::None:
	default:
		return nullptr;
	}
}

USkeletalMesh* UProtoAppearanceComponent::GetCurrentMesh() const
{
	if (IsValid(AppearanceData) && IsValid(AppearanceData->CharacterMesh))
	{
		return AppearanceData->CharacterMesh;
	}

	return GetMeshForSex(Sex);
}

UMaterialInterface* UProtoAppearanceComponent::GetSkinMaterialForRace(EProtoCharacterRace RequestedRace) const
{
	switch (RequestedRace)
	{
	case EProtoCharacterRace::AfricanAmerican:
		return AfricanAmericanSkinMaterial;
	case EProtoCharacterRace::Asian:
		return AsianSkinMaterial;
	case EProtoCharacterRace::Caucasian:
		return CaucasianSkinMaterial;
	case EProtoCharacterRace::Hispanic:
		return HispanicSkinMaterial;
	case EProtoCharacterRace::None:
	default:
		return nullptr;
	}
}

UMaterialInterface* UProtoAppearanceComponent::GetCurrentSkinMaterial() const
{
	if (IsValid(AppearanceData))
	{
		return AppearanceData->SkinMaterial;
	}

	return GetSkinMaterialForRace(Race);
}

FName UProtoAppearanceComponent::GetCurrentSkinColorParameterName() const
{
	if (IsValid(AppearanceData))
	{
		return AppearanceData->SkinColorParameterName;
	}

	return SkinColorParameterName;
}

FLinearColor UProtoAppearanceComponent::GetCurrentSkinColor() const
{
	if (IsValid(AppearanceData))
	{
		return AppearanceData->SkinColor;
	}

	return GetSkinColorForRace(Race);
}

TArray<int32> UProtoAppearanceComponent::GetCurrentSkinMaterialSlots() const
{
	if (IsValid(AppearanceData))
	{
		return AppearanceData->SkinMaterialSlots;
	}

	return SkinMaterialSlots;
}

FLinearColor UProtoAppearanceComponent::GetSkinColorForRace(EProtoCharacterRace RequestedRace) const
{
	switch (RequestedRace)
	{
	case EProtoCharacterRace::AfricanAmerican:
		return AfricanAmericanSkinColor;
	case EProtoCharacterRace::Asian:
		return AsianSkinColor;
	case EProtoCharacterRace::Caucasian:
		return CaucasianSkinColor;
	case EProtoCharacterRace::Hispanic:
		return HispanicSkinColor;
	case EProtoCharacterRace::None:
	default:
		return FLinearColor::White;
	}
}

void UProtoAppearanceComponent::ApplySkinColor()
{
	if (Race == EProtoCharacterRace::None && !IsValid(AppearanceData))
	{
		return;
	}

	USkeletalMeshComponent* OwnerMesh = GetOwnerMesh();
	if (!IsValid(OwnerMesh))
	{
		return;
	}

	const FName CurrentSkinColorParameterName = GetCurrentSkinColorParameterName();
	const FLinearColor SkinColor = GetCurrentSkinColor();
	UMaterialInterface* SkinMaterial = GetCurrentSkinMaterial();
	const TArray<int32> MaterialSlots = GetResolvedSkinMaterialSlots(OwnerMesh);
	DynamicSkinMaterials.Reset();

	if (IsValid(SkinMaterial))
	{
		for (const int32 MaterialSlot : MaterialSlots)
		{
			OwnerMesh->SetMaterial(MaterialSlot, SkinMaterial);
		}

		return;
	}

	for (const int32 MaterialSlot : MaterialSlots)
	{
		if (UMaterialInstanceDynamic* DynamicMaterial = OwnerMesh->CreateDynamicMaterialInstance(MaterialSlot))
		{
			if (!CurrentSkinColorParameterName.IsNone())
			{
				DynamicMaterial->SetVectorParameterValue(CurrentSkinColorParameterName, SkinColor);
			}
			DynamicSkinMaterials.Add(DynamicMaterial);
		}
	}
}

TArray<int32> UProtoAppearanceComponent::GetResolvedSkinMaterialSlots(const USkeletalMeshComponent* OwnerMesh) const
{
	TArray<int32> MaterialSlots;
	if (!IsValid(OwnerMesh))
	{
		return MaterialSlots;
	}

	const TArray<int32> CurrentSkinMaterialSlots = GetCurrentSkinMaterialSlots();
	if (CurrentSkinMaterialSlots.Num() > 0)
	{
		for (const int32 MaterialSlot : CurrentSkinMaterialSlots)
		{
			if (MaterialSlot >= 0 && MaterialSlot < OwnerMesh->GetNumMaterials())
			{
				MaterialSlots.Add(MaterialSlot);
			}
		}

		return MaterialSlots;
	}

	for (int32 MaterialIndex = 0; MaterialIndex < OwnerMesh->GetNumMaterials(); ++MaterialIndex)
	{
		MaterialSlots.Add(MaterialIndex);
	}

	return MaterialSlots;
}
