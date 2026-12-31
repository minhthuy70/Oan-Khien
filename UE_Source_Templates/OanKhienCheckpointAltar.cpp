#include "OanKhienCheckpointAltar.h"
#include "Kismet/GameplayStatics.h"
#include "OanKhienCharacterBase.h"
#include "InventoryComponent.h"
#include "RuleManagerComponent.h"
#include "EvidenceBoardComponent.h"
#include "OanKhienSaveGame.h"

void AOanKhienCheckpointAltar::OnInteract_Implementation(AActor* Interactor)
{
	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(Interactor);
	if (!Player || !Player->Inventory)
	{
		return;
	}

	if (!Player->Inventory->RemoveItem(FName("ITM_Incense"), 1))
	{
		return;
	}

	bAlreadyLit = true;
	if (Player->RuleManager)
	{
		Player->RuleManager->ModifyCurse(-30.0f);
		if (bIsMainHouseAltar)
		{
			Player->RuleManager->bMainAltarIncenseLit = true;
		}
	}

	if (UOanKhienSaveGame* SaveObj = Cast<UOanKhienSaveGame>(UGameplayStatics::CreateSaveGameObject(UOanKhienSaveGame::StaticClass())))
	{
		SaveObj->CurrentChapter = ChapterNumber;
		SaveObj->PlayerTransform = Player->GetActorTransform();
		SaveObj->SavedCurse = Player->RuleManager ? Player->RuleManager->CurrentCurse : 0.0f;
		SaveObj->SavedBattery = Player->BatteryPercent;
		SaveObj->InventoryItems = Player->Inventory->Items;
		SaveObj->BaguaMirrorUsesLeft = Player->Inventory->BaguaMirrorUsesLeft;
		SaveObj->bMainAltarIncenseLit = Player->RuleManager ? Player->RuleManager->bMainAltarIncenseLit : false;
		SaveObj->OpenedDoorsOrSolvedPuzzles = Player->UnlockedDoorIDs;
		if (Player->EvidenceBoard)
		{
			SaveObj->CollectedClues = Player->EvidenceBoard->CollectedClues;
			SaveObj->UnlockedDeductions = Player->EvidenceBoard->UnlockedDeductions;
		}
		UGameplayStatics::SaveGameToSlot(SaveObj, TEXT("OanKhienSlot01"), 0);
	}

	OnIncenseLitVisuals();
}

FText AOanKhienCheckpointAltar::GetInteractPrompt_Implementation() const
{
	return FText::FromString(TEXT("[E] Thắp Nhang trầm (Lưu game & -30% Oán Khí)"));
}
