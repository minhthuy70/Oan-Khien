#include "OanKhienCombinationLockActor.h"
#include "OanKhienCharacterBase.h"
#include "InventoryComponent.h"
#include "EvidenceBoardComponent.h"

void AOanKhienCombinationLockActor::OnInteract_Implementation(AActor* Interactor)
{
	if (!bIsSolved)
	{
		OnOpenKeypadUI();
	}
}

bool AOanKhienCombinationLockActor::TrySubmitCode(const FString& EnteredCode, AActor* PlayerActor)
{
	if (bIsSolved || EnteredCode != CorrectCode)
	{
		return false;
	}

	bIsSolved = true;
	if (AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(PlayerActor))
	{
		if (RewardItemID != NAME_None && Player->Inventory)
		{
			Player->Inventory->AddItem(RewardItemID, 1);
		}
		if (RewardClueID != NAME_None && Player->EvidenceBoard)
		{
			Player->EvidenceBoard->CollectClue(RewardClueID);
		}
		if (LockSaveID != NAME_None)
		{
			Player->UnlockedDoorIDs.Add(LockSaveID);
		}
	}

	OnCombinationSolved.Broadcast(LockSaveID);
	return true;
}

FText AOanKhienCombinationLockActor::GetInteractPrompt_Implementation() const
{
	return bIsSolved ? FText::FromString(TEXT("Đã mở khóa")) : FText::FromString(TEXT("[E] Nhập mật mã khóa"));
}
