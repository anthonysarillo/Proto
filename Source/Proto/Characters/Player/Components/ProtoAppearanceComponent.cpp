// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoAppearanceComponent.h"

#include "Components/SkeletalMeshComponent.h"
#include "Data/Appearance/ProtoAppearanceData.h"
#include "GameFramework/Character.h"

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

		UE_LOG(LogTemp, Log, TEXT("Appearance applied from data: %s Sex=%d Race=%d Mesh=%s SkinMaterial=%s."),
			*GetNameSafe(AppearanceData),
			static_cast<int32>(Sex),
			static_cast<int32>(Race),
			*GetNameSafe(AppearanceData->CharacterMesh),
			*GetNameSafe(AppearanceData->SkinMaterial));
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
	ApplySkinMaterial();
}

void UProtoAppearanceComponent::SetFaceId(FName NewFaceId)
{
	FaceId = NewFaceId;
}

void UProtoAppearanceComponent::SetHairId(FName NewHairId)
{
	HairId = NewHairId;
}

FProtoSavedAppearanceState UProtoAppearanceComponent::MakeSaveData() const
{
	FProtoSavedAppearanceState SaveData;
	SaveData.Sex = Sex;
	SaveData.Race = Race;
	SaveData.AppearanceData = AppearanceData;
	SaveData.FaceId = FaceId;
	SaveData.HairId = HairId;
	return SaveData;
}

void UProtoAppearanceComponent::ApplySaveData(const FProtoSavedAppearanceState& SaveData)
{
	Sex = SaveData.Sex;
	Race = SaveData.Race;
	AppearanceData = SaveData.AppearanceData.LoadSynchronous();
	FaceId = SaveData.FaceId;
	HairId = SaveData.HairId;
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

	ApplySkinMaterial();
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

USkeletalMesh* UProtoAppearanceComponent::GetCurrentMesh() const
{
	if (IsValid(AppearanceData) && IsValid(AppearanceData->CharacterMesh))
	{
		return AppearanceData->CharacterMesh;
	}

	return nullptr;
}

TArray<int32> UProtoAppearanceComponent::GetCurrentSkinMaterialSlots() const
{
	if (IsValid(AppearanceData))
	{
		return AppearanceData->SkinMaterialSlots;
	}

	return TArray<int32>();
}

void UProtoAppearanceComponent::ApplySkinMaterial()
{
	USkeletalMeshComponent* OwnerMesh = GetOwnerMesh();
	if (!IsValid(OwnerMesh) || !IsValid(AppearanceData) || !IsValid(AppearanceData->SkinMaterial))
	{
		return;
	}

	const TArray<int32> MaterialSlots = GetResolvedSkinMaterialSlots(OwnerMesh);
	for (const int32 MaterialSlot : MaterialSlots)
	{
		OwnerMesh->SetMaterial(MaterialSlot, AppearanceData->SkinMaterial);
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
