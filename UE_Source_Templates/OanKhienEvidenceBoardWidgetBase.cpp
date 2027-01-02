#include "OanKhienEvidenceBoardWidgetBase.h"
#include "EvidenceBoardComponent.h"

void UOanKhienEvidenceBoardWidgetBase::HandleCardClicked(FName ClickedClueID, UEvidenceBoardComponent* BoardComponent)
{
	if (ClickedClueID.IsNone() || !BoardComponent)
	{
		return;
	}

	if (FirstSelectedCard.IsNone())
	{
		FirstSelectedCard = ClickedClueID;
		return;
	}

	if (FirstSelectedCard == ClickedClueID)
	{
		FirstSelectedCard = NAME_None;
		return;
	}

	const FName CardA = FirstSelectedCard;
	const FName CardB = ClickedClueID;
	FirstSelectedCard = NAME_None;

	const FName Deduction = BoardComponent->TryLinkEvidence(CardA, CardB);
	if (Deduction != NAME_None)
	{
		OnEvidencePairLinked.Broadcast(CardA, CardB, Deduction);
	}
	else
	{
		OnEvidencePairRejected.Broadcast(CardA, CardB);
	}
}
