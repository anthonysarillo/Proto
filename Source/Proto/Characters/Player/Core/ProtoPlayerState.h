// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Subsystems/ProtoCharacterCreationSubsystem.h"
#include "ProtoPlayerState.generated.h"

class UProtoProgressionComponent;
class UProtoChallengeComponent;
class UProtoConditionComponent;
class UProtoEventComponent;
class UProtoHumanComponent;
class UProtoHonorComponent;
class UProtoPerkComponent;
class UProtoRespectComponent;
class UProtoTalentComponent;
class UProtoTribeComponent;

UCLASS()
class PROTO_API AProtoPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AProtoPlayerState();

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoProgressionComponent* GetProgressionComponent() const { return ProgressionComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoConditionComponent* GetConditionComponent() const { return ConditionComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoHumanComponent* GetHumanComponent() const { return HumanComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoTalentComponent* GetTalentComponent() const { return TalentComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoPerkComponent* GetPerkComponent() const { return PerkComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoChallengeComponent* GetChallengeComponent() const { return ChallengeComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoHonorComponent* GetHonorComponent() const { return HonorComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoRespectComponent* GetRespectComponent() const { return RespectComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoEventComponent* GetEventComponent() const { return EventComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoTribeComponent* GetTribeComponent() const { return TribeComponent; }

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|CharacterCreation")
	void ApplyCharacterCreationData(const FProtoCharacterCreationData& CharacterCreationData);

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoProgressionComponent> ProgressionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoConditionComponent> ConditionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoHumanComponent> HumanComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoTalentComponent> TalentComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPerkComponent> PerkComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoChallengeComponent> ChallengeComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoHonorComponent> HonorComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoRespectComponent> RespectComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoEventComponent> EventComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoTribeComponent> TribeComponent;
};
