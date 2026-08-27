// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProtoRestActor.generated.h"

class UBoxComponent;
class UProtoContactableComponent;
class UProtoContactableData;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class PROTO_API AProtoRestActor : public AActor
{
	GENERATED_BODY()

public:
	AProtoRestActor();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintPure, Category="Proto|Rest|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Rest|Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Rest|Components")
	TObjectPtr<UStaticMeshComponent> RestMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Rest|Components")
	TObjectPtr<UBoxComponent> ContactCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Rest|Components")
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Rest|Contact")
	TObjectPtr<UProtoContactableData> ContactableData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Rest|Contact")
	FText DisplayName = NSLOCTEXT("ProtoRestActor", "DefaultRestName", "Bed");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Rest|Contact")
	FText SleepActionText = NSLOCTEXT("ProtoRestActor", "DefaultSleepAction", "E) Sleep");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Rest|Contact")
	FText PromptDetailText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Rest|Rules")
	bool bOwned = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Rest|Rules", meta=(EditCondition="bOwned"))
	FText OwnedFailureText = NSLOCTEXT("ProtoRestActor", "OwnedFailure", "You cannot sleep in an owned bed.");

	UFUNCTION()
	void HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor);

private:
	void RefreshContactInfo();
};
