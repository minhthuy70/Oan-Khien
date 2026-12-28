#include "InventoryComponent.h"

bool UInventoryComponent::AddItem(FName ItemID, int32 Amount)
{
	if (ItemID.IsNone() || Amount <= 0)
	{
		return false;
	}

	int32 MaxStack = 99;
	if (ItemsDataTable)
	{
		if (const FItemDataRow* Row = ItemsDataTable->FindRow<FItemDataRow>(ItemID, TEXT("AddItem")))
		{
			MaxStack = FMath::Max(1, Row->MaxStack);
		}
	}

	const int32 Current = Items.FindRef(ItemID);
	const int32 Next = FMath::Min(MaxStack, Current + Amount);
	Items.Add(ItemID, Next);
	OnInventoryChanged.Broadcast(ItemID, Next);
	return Next > Current;
}

bool UInventoryComponent::RemoveItem(FName ItemID, int32 Amount)
{
	if (!HasItem(ItemID, Amount))
	{
		return false;
	}

	const int32 Remaining = Items[ItemID] - Amount;
	if (Remaining <= 0)
	{
		Items.Remove(ItemID);
		OnInventoryChanged.Broadcast(ItemID, 0);
	}
	else
	{
		Items.Add(ItemID, Remaining);
		OnInventoryChanged.Broadcast(ItemID, Remaining);
	}
	return true;
}

bool UInventoryComponent::HasItem(FName ItemID, int32 MinAmount) const
{
	return Items.FindRef(ItemID) >= MinAmount;
}

bool UInventoryComponent::TryUseBaguaMirrorRepel()
{
	if (!HasItem(FName("ITM_BaguaMirror")))
	{
		return false;
	}

	BaguaMirrorUsesLeft = FMath::Max(0, BaguaMirrorUsesLeft - 1);
	OnBaguaMirrorCracked.Broadcast(BaguaMirrorUsesLeft);

	if (BaguaMirrorUsesLeft <= 0)
	{
		RemoveItem(FName("ITM_BaguaMirror"), 1);
		AddItem(FName("ITM_BaguaMirror_Cracked"), 1);
	}
	return true;
}

bool UInventoryComponent::TryCombineItems(FName ItemA, FName ItemB, FName& OutResultItemID)
{
	const bool bIsPurifyCombo =
		(ItemA == FName("ITM_Salt") && ItemB == FName("ITM_Ash")) ||
		(ItemA == FName("ITM_Ash") && ItemB == FName("ITM_Salt"));

	if (bIsPurifyCombo && HasItem(FName("ITM_Salt")) && HasItem(FName("ITM_Ash")))
	{
		RemoveItem(FName("ITM_Salt"), 1);
		RemoveItem(FName("ITM_Ash"), 1);
		OutResultItemID = FName("ITM_PurifyBundle");
		AddItem(OutResultItemID, 1);
		return true;
	}

	OutResultItemID = NAME_None;
	return false;
}
