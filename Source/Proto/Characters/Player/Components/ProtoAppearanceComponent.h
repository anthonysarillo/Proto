// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Subsystems/ProtoCharacterCreationSubsystem.h"
#include "ProtoAppearanceComponent.generated.h"

class UProtoAppearanceData;
class USkeletalMesh;
class USkeletalMeshComponent;
class UMaterialInterface;
class UMaterialInstanceDynamic;

USTRUCT(BlueprintType)
struct FProtoSavedAppearanceState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Appearance")
	EProtoCharacterSex Sex = EProtoCharacterSex::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Appearance")
	EProtoCharacterRace Race = EProtoCharacterRace::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Appearance")
	TSoftObjectPtr<UProtoAppearanceData> AppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Appearance")
	FName FaceId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Appearance")
	FName HairId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Appearance")
	FLinearColor HairColor = FLinearColor::Black;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoAppearanceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoAppearanceComponent();
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void ApplyCharacterCreationData(const FProtoCharacterCreationData& CharacterCreationData);

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void SetAppearance(EProtoCharacterSex NewSex, EProtoCharacterRace NewRace);

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void SetAppearanceData(UProtoAppearanceData* NewAppearanceData);

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	UProtoAppearanceData* GetAppearanceData() const { return AppearanceData; }

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void SetSex(EProtoCharacterSex NewSex);

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void SetRace(EProtoCharacterRace NewRace);

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void SetFaceId(FName NewFaceId);

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void SetHairId(FName NewHairId);

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void SetHairColor(FLinearColor NewHairColor);

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	EProtoCharacterSex GetSex() const { return Sex; }

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	EProtoCharacterRace GetRace() const { return Race; }

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	FName GetFaceId() const { return FaceId; }

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	FName GetHairId() const { return HairId; }

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	FLinearColor GetHairColor() const { return HairColor; }

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	FProtoSavedAppearanceState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void ApplySaveData(const FProtoSavedAppearanceState& SaveData);

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void ApplyCurrentAppearance();

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Data", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> DefaultAppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Mesh", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USkeletalMesh> MaleMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Mesh", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USkeletalMesh> FemaleMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Skin", meta=(AllowPrivateAccess="true"))
	FName SkinColorParameterName = TEXT("SkinColor");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Skin", meta=(AllowPrivateAccess="true"))
	TArray<int32> SkinMaterialSlots;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Skin", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UMaterialInterface> AfricanAmericanSkinMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Skin", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UMaterialInterface> AsianSkinMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Skin", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UMaterialInterface> CaucasianSkinMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Skin", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UMaterialInterface> HispanicSkinMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Skin", meta=(AllowPrivateAccess="true"))
	FLinearColor AfricanAmericanSkinColor = FLinearColor(0.28f, 0.16f, 0.09f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Skin", meta=(AllowPrivateAccess="true"))
	FLinearColor AsianSkinColor = FLinearColor(0.74f, 0.54f, 0.36f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Skin", meta=(AllowPrivateAccess="true"))
	FLinearColor CaucasianSkinColor = FLinearColor(0.86f, 0.64f, 0.47f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Skin", meta=(AllowPrivateAccess="true"))
	FLinearColor HispanicSkinColor = FLinearColor(0.56f, 0.34f, 0.20f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance", meta=(AllowPrivateAccess="true"))
	bool bApplyAppearanceOnBeginPlay = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Appearance", meta=(AllowPrivateAccess="true"))
	EProtoCharacterSex Sex = EProtoCharacterSex::None;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Appearance", meta=(AllowPrivateAccess="true"))
	EProtoCharacterRace Race = EProtoCharacterRace::None;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Appearance", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> AppearanceData;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Appearance", meta=(AllowPrivateAccess="true"))
	FName FaceId = NAME_None;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Appearance", meta=(AllowPrivateAccess="true"))
	FName HairId = NAME_None;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Appearance", meta=(AllowPrivateAccess="true"))
	FLinearColor HairColor = FLinearColor::Black;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInstanceDynamic>> DynamicSkinMaterials;

	USkeletalMeshComponent* GetOwnerMesh() const;
	USkeletalMesh* GetMeshForSex(EProtoCharacterSex RequestedSex) const;
	USkeletalMesh* GetCurrentMesh() const;
	UMaterialInterface* GetCurrentSkinMaterial() const;
	FName GetCurrentSkinColorParameterName() const;
	FLinearColor GetCurrentSkinColor() const;
	TArray<int32> GetCurrentSkinMaterialSlots() const;
	UMaterialInterface* GetSkinMaterialForRace(EProtoCharacterRace RequestedRace) const;
	FLinearColor GetSkinColorForRace(EProtoCharacterRace RequestedRace) const;
	void ApplySkinColor();
	TArray<int32> GetResolvedSkinMaterialSlots(const USkeletalMeshComponent* OwnerMesh) const;
};
