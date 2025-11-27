#pragma once

#include "Components/ActorComponent.h"
#include "ENoteType.h"
#include "FScoreData.h"
#include "FMusicNote.h"
#include "ScoreGenerator.generated.h"

UCLASS(BlueprintType, Blueprintable, DefaultToInstanced, EditInlineNew)
class UScoreGenerator : public UObject
{
public:
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Seed;

	UFUNCTION(BlueprintCallable, Category = "Music")
	FScoreData GenerateRandomScore();
	
	void GenerateScale(FRandomStream Rand);
	void GenerateAvailableNoteTypes(const FRandomStream Rand, const FScoreData& Score);
	void GeneratePossibleNoteStartTimes(const FRandomStream Rand, const FScoreData& Score);
	FMusicNote GenerateNote(const FRandomStream Rand, const FScoreData& Score, const int32 Measure);

	TArray<int32> NotesInCurrentScale;
	TArray<ENoteType> NoteTypes = {ENoteType::Whole, ENoteType::Half, ENoteType::Quarter, ENoteType::Eighth, ENoteType::Sixteenth};
	TArray<ENoteType> AvailableNoteTypes;
	TArray<float> PossibleNoteStartTimes;
};
