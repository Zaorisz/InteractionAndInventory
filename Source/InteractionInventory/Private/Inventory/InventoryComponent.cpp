#include "Inventory/InventoryComponent.h"
#include "EnhancedInputComponent.h"
#include "Inventory/InventoryItemData.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


int32 UInventoryComponent::TryAddToInventory(UInventoryItemData* Item, int32 Quantity)
{
	if (!IsValid(Item) || Quantity <= 0)
	{
		return Quantity;
	}

	if (Item->Stackable)
	{
		for (FInventoryCell& Cell : Inventory)
		{
			if (Cell.InventoryItem == Item &&
				Cell.Quantity < Item->StackSize)
			{
				int32 SpaceAvailable = Item->StackSize - Cell.Quantity;

				if (Quantity >= SpaceAvailable)
				{
					Cell.Quantity = Item->StackSize;
					Quantity -= SpaceAvailable;
				}
				else
				{
					Cell.Quantity += Quantity;
					Quantity = 0;
					return Quantity;
				}
			}
		}
	}
	while (Quantity > 0)
	{
		if (Inventory.Num() >= InventorySize)
		{
			return Quantity;
		}

		int32 StackAmount = Item->Stackable
			                    ? FMath::Min(Quantity, Item->StackSize)
			                    : 1;

		Inventory.Add(FInventoryCell(Item, StackAmount));

		Quantity -= StackAmount;
	}

	return Quantity;
}

bool UInventoryComponent::TryRemoveFromInventory(int32 IndexToRemove)
{
	if (Inventory.IsValidIndex(IndexToRemove))
	{
		Inventory.RemoveAt(IndexToRemove);
		return true;
	}
	return false;
}

void UInventoryComponent::SetupInputBinding(UEnhancedInputComponent* EnhancedInputComponent)
{
	if (!EnhancedInputComponent || !OpenInventoryAction)
	{
		return;
	}

	EnhancedInputComponent->BindAction(OpenInventoryAction, ETriggerEvent::Triggered, this,
	                                   &UInventoryComponent::TryOpenInventory);
}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UInventoryComponent::TryOpenInventory(const FInputActionValue& Value)
{
	OpenInventory();
}

void UInventoryComponent::OpenInventory_Implementation()
{
}
