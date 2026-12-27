#include "EvidenceBoardComponent.h"

void UEvidenceBoardComponent::CollectClue(FName ClueID)
{
	if (!CollectedClues.Contains(ClueID))
	{
		CollectedClues.Add(ClueID);
		OnClueCollected.Broadcast(ClueID);
	}
}

bool UEvidenceBoardComponent::MatchPair(FName A, FName B, FName Target1, FName Target2)
{
	return (A == Target1 && B == Target2) || (A == Target2 && B == Target1);
}

FName UEvidenceBoardComponent::TryLinkEvidence(FName CardA, FName CardB)
{
	FName Result = NAME_None;

	if (MatchPair(CardA, CardB, FName("C01"), FName("C03")))
	{
		Result = FName("D01");
	}
	else if (MatchPair(CardA, CardB, FName("C04"), FName("C05")))
	{
		Result = FName("D02");
	}
	else if (MatchPair(CardA, CardB, FName("C06"), FName("C07")))
	{
		Result = FName("D03");
	}
	else if (MatchPair(CardA, CardB, FName("C08"), FName("C09")))
	{
		Result = FName("D04");
	}
	else if (MatchPair(CardA, CardB, FName("C02"), FName("C12")))
	{
		Result = FName("D05");
	}
	else if (MatchPair(CardA, CardB, FName("C13"), FName("C15")) || MatchPair(CardA, CardB, FName("C14"), FName("D05")))
	{
		Result = FName("D06");
	}

	if (Result != NAME_None && !UnlockedDeductions.Contains(Result))
	{
		UnlockedDeductions.Add(Result);
		OnDeductionUnlocked.Broadcast(Result);
		if (Result == FName("D06"))
		{
			OnFullTruthRevealed.Broadcast();
		}
	}

	return Result;
}
