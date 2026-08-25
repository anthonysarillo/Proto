// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Contact/ProtoContactTypes.h"
#include "ProtoContactableComponent.generated.h"

class UProtoContactableComponent;
class UProtoContactableData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnProtoContacted, UProtoContactableComponent*, ContactableComponent, AActor*, ContactingActor);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoContactableComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoContactableComponent();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Proto|Contact")
	bool Contact(AActor* ContactingActor);

	UFUNCTION(BlueprintCallable, Category="Proto|Contact")
	void ApplyContactableData();

	UFUNCTION(BlueprintCallable, Category="Proto|Contact")
	void SetContactableData(UProtoContactableData* NewContactableData);

	UFUNCTION(BlueprintCallable, Category="Proto|Contact")
	void SetRuntimeContactInfo(EProtoContactableType NewContactableType, const FText& NewDisplayName, const FText& NewActionText, const FText& NewPromptDetailText, bool bNewCanContact);

	UFUNCTION(BlueprintPure, Category="Proto|Contact")
	bool CanContact() const { return bCanContact; }

	UFUNCTION(BlueprintPure, Category="Proto|Contact")
	FText GetDisplayName() const { return DisplayName; }

	UFUNCTION(BlueprintPure, Category="Proto|Contact")
	FText GetActionText() const { return ActionText; }

	UFUNCTION(BlueprintPure, Category="Proto|Contact")
	FText GetPromptDetailText() const { return PromptDetailText; }

	UFUNCTION(BlueprintPure, Category="Proto|Contact")
	EProtoContactableType GetContactableType() const { return ContactableType; }

	UFUNCTION(BlueprintPure, Category="Proto|Contact")
	UProtoContactableData* GetContactableData() const { return ContactableData; }

	UPROPERTY(BlueprintAssignable, Category="Proto|Contact")
	FOnProtoContacted OnContacted;

protected:
	UFUNCTION(BlueprintNativeEvent, Category="Proto|Contact")
	void HandleContacted(AActor* ContactingActor);
	virtual void HandleContacted_Implementation(AActor* ContactingActor);

private:
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Contact|Data", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoContactableData> ContactableData = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Contact", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	EProtoContactableType ContactableType = EProtoContactableType::None;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Contact", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	FText DisplayName = NSLOCTEXT("ProtoContact", "DefaultContactableName", "Contactable");

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Contact", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	FText ActionText = NSLOCTEXT("ProtoContact", "DefaultContactableAction", "E) Contact");

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Contact", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	FText PromptDetailText;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Contact", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	bool bCanContact = true;
};
