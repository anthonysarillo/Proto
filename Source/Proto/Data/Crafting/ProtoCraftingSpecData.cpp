// Sarillo Creative Co.

#include "Data/Crafting/ProtoCraftingSpecData.h"

#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Items/ProtoItemData.h"

TArray<FText> UProtoCraftingSpecData::ValidateData() const
{
	TArray<FText> Warnings;

	if (SpecId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoCraftingSpecValidation", "MissingSpecId", "SpecId is None."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoCraftingSpecValidation", "MissingDisplayName", "DisplayName is empty."));
	}

	if (!IsValid(CraftedItemData.Get()))
	{
		Warnings.Add(NSLOCTEXT("ProtoCraftingSpecValidation", "MissingCraftedItem", "CraftedItemData is not set."));
	}

	if (Ingredients.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoCraftingSpecValidation", "MissingIngredients", "Ingredients is empty."));
	}

	for (const FProtoCraftingIngredient& Ingredient : Ingredients)
	{
		if (!IsValid(Ingredient.ItemData.Get()))
		{
			Warnings.Add(NSLOCTEXT("ProtoCraftingSpecValidation", "MissingIngredientItem", "Ingredient has no ItemData."));
		}

		if (Ingredient.Quantity <= 0)
		{
			Warnings.Add(NSLOCTEXT("ProtoCraftingSpecValidation", "InvalidIngredientQuantity", "Ingredient quantity must be at least 1."));
		}
	}

	for (const FProtoHumanCheck& HumanRequirement : HumanRequirements)
	{
		if (HumanRequirement.RequiredValue < 1 || HumanRequirement.RequiredValue > 10)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoCraftingSpecValidation", "InvalidHumanRequirement", "Human requirement {0} has a RequiredValue outside 1-10."),
				UProtoHumanComponent::GetHumanAttributeDisplayName(HumanRequirement.HumanAttribute)));
		}
	}

	for (const FProtoTalentCheck& TalentRequirement : TalentRequirements)
	{
		if (!IsValid(TalentRequirement.TalentData.Get()))
		{
			Warnings.Add(NSLOCTEXT("ProtoCraftingSpecValidation", "MissingTalentRequirement", "Talent requirement has no TalentData."));
		}
	}

	return Warnings;
}

FText UProtoCraftingSpecData::MakeRecipeText() const
{
	TArray<FText> Lines;
	if (!Description.IsEmpty())
	{
		Lines.Add(Description);
	}

	if (!UnpackedDescription.IsEmpty())
	{
		Lines.Add(UnpackedDescription);
	}

	if (IsValid(CraftedItemData.Get()))
	{
		Lines.Add(FText::Format(
			NSLOCTEXT("ProtoCraftingSpecData", "CraftsLineFormat", "Crafts: {0} x{1}"),
			CraftedItemData->DisplayName,
			FText::AsNumber(FMath::Max(1, CraftedQuantity))));
	}

	if (!Ingredients.IsEmpty())
	{
		Lines.Add(NSLOCTEXT("ProtoCraftingSpecData", "IngredientsHeader", "Ingredients:"));
		for (const FProtoCraftingIngredient& Ingredient : Ingredients)
		{
			if (IsValid(Ingredient.ItemData.Get()))
			{
				Lines.Add(FText::Format(
					NSLOCTEXT("ProtoCraftingSpecData", "IngredientLineFormat", "{0} x{1}"),
					Ingredient.ItemData->DisplayName,
					FText::AsNumber(FMath::Max(1, Ingredient.Quantity))));
			}
		}
	}

	return Lines.IsEmpty() ? FText::GetEmpty() : FText::Join(FText::FromString(TEXT("\n")), Lines);
}
