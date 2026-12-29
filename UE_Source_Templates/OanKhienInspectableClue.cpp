#include "OanKhienInspectableClue.h"
#include "OanKhienCharacterBase.h"
#include "InventoryComponent.h"
#include "EvidenceBoardComponent.h"

void AOanKhienInspectableClue::OnInteract_Implementation(AActor* Interactor)
{
	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(Interactor);
	if (!Player)
	{
		return;
	}

	if (ClueID != NAME_None && Player->EvidenceBoard)
	{
		Player->EvidenceBoard->CollectClue(ClueID);
	}

	if (ItemID != NAME_None && Player->Inventory)
	{
		Player->Inventory->AddItem(ItemID, ItemAmount);
	}

	if (bDiscoverRuleOnInteract && Player->RuleManager)
	{
		Player->RuleManager->DiscoverRule(RuleToDiscover);
	}

	if (TriggerFlashbackIndex > 0)
	{
		OnFlashbackTriggered.Broadcast(TriggerFlashbackIndex);
	}

	if (bDestroyAfterCollect)
	{
		Destroy();
	}
}

FText AOanKhienInspectableClue::GetInteractPrompt_Implementation() const
{
	return CustomPrompt;
}
