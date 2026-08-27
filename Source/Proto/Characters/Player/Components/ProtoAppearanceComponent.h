// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Subsystems/ProtoCharacterCreationSubsystem.h"
#include "ProtoAppearanceComponent.generated.h"

class UProtoAppearanceData;
class USkeletalMesh;
class USkeletalMeshComponent;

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

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	EProtoCharacterSex GetSex() const { return Sex; }

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	EProtoCharacterRace GetRace() const { return Race; }

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	FName GetFaceId() const { return FaceId; }

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	FName GetHairId() const { return HairId; }

	UFUNCTION(BlueprintPure, Category="Proto|Appearance")
	FProtoSavedAppearanceState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void ApplySaveData(const FProtoSavedAppearanceState& SaveData);

	UFUNCTION(BlueprintCallable, Category="Proto|Appearance")
	void ApplyCurrentAppearance();

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance|Data", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceData> DefaultAppearanceData;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Appearance", meta=(AllowPrivateAccess="true"))
	bool bApplyAppearanceOnBeginPlay = true;

	UPROPERTY(Transient)
	EProtoCharacterSex Sex = EProtoCharacterSex::None;

	UPROPERTY(Transient)
	EProtoCharacterRace Race = EProtoCharacterRace::None;

	UPROPERTY(Transient)
	TObjectPtr<UProtoAppearanceData> AppearanceData;

	UPROPERTY(Transient)
	FName FaceId = NAME_None;

	UPROPERTY(Transient)
	FName HairId = NAME_None;

	USkeletalMeshComponent* GetOwnerMesh() const;
	USkeletalMesh* GetCurrentMesh() const;
	TArray<int32> GetCurrentSkinMaterialSlots() const;
	void ApplySkinMaterial();
	TArray<int32> GetResolvedSkinMaterialSlots(const USkeletalMeshComponent* OwnerMesh) const;
};
