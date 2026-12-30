#include "OanKhienGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "OanKhienCharacterBase.h"
#include "OanKhienSaveGame.h"
#include "InventoryComponent.h"
#include "RuleManagerComponent.h"
#include "EvidenceBoardComponent.h"

AOanKhienGameMode::AOanKhienGameMode()
{
	DefaultPawnClass = AOanKhienCharacterBase::StaticClass();
}

bool AOanKhienGameMode::DoesSaveExist() const
{
	return UGameplayStatics::DoesSaveGameExist(ActiveSaveSlotName, 0);
}

bool AOanKhienGameMode::LoadGameProgress(AActor* PlayerActor)
{
	if (!DoesSaveExist())
	{
		return false;
	}

	UOanKhienSaveGame* Loaded = Cast<UOanKhienSaveGame>(UGameplayStatics::LoadGameFromSlot(ActiveSaveSlotName, 0));
	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(PlayerActor);
	if (!Loaded || !Player)
	{
		return false;
	}

	Player->SetActorTransform(Loaded->PlayerTransform);
	Player->BatteryPercent = Loaded->SavedBattery;

	if (Player->RuleManager)
	{
		Player->RuleManager->CurrentCurse = Loaded->SavedCurse;
		Player->RuleManager->bMainAltarIncenseLit = Loaded->bMainAltarIncenseLit;
	}

	if (Player->Inventory)
	{
		Player->Inventory->Items = Loaded->InventoryItems;
		Player->Inventory->BaguaMirrorUsesLeft = Loaded->BaguaMirrorUsesLeft;
	}

	if (Player->EvidenceBoard)
	{
		Player->EvidenceBoard->CollectedClues = Loaded->CollectedClues;
		Player->EvidenceBoard->UnlockedDeductions = Loaded->UnlockedDeductions;
	}

	return true;
}
