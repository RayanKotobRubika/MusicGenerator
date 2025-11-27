#include "ScoreGenerator.h"

#include "MusicInterpreterHelper.h"

FScoreData UScoreGenerator::GenerateRandomScore()
{
	FScoreData Score;

	FRandomStream Rand(Seed);

	GenerateScale(Rand);

	Score.Bpm = Rand.RandRange(60, 200);
	Score.Bpm -= Score.Bpm % 5;
	Score.BpmNoteType = NoteTypes[Rand.RandRange(0, NoteTypes.Num() - 1)];

	TArray<int32> NoteEntitiesPerMesure = {1, 2, 4, 6, 8, 12, 16};
	Score.NotesPerMesure = NoteEntitiesPerMesure[Rand.RandRange(0, NoteEntitiesPerMesure.Num() - 1)];
	
	TArray<int32> MesureNumbers = {8, 12, 16, 24, 32};
	Score.NumMeasures = MesureNumbers[Rand.RandRange(2, MesureNumbers.Num() - 1)];

	Score.MeasureNoteType = NoteTypes[Rand.RandRange(0, NoteTypes.Num() - 1)];
	GeneratePossibleNoteStartTimes(Rand, Score);
	GenerateAvailableNoteTypes(Rand, Score);

	for (int32 Measure = 0; Measure < Score.NumMeasures; Measure++)
	{
		int32 NotesInMeasure = Rand.RandRange(1, Score.NotesPerMesure * 2);

		for (int32 i = 0; i < NotesInMeasure; ++i)
		{
			Score.Notes.Add(GenerateNote(Rand, Score, Measure));
		}
	}

	return Score;
}

void UScoreGenerator::GenerateScale(FRandomStream Rand)
{
	NotesInCurrentScale.Empty();

	TArray<int> MajorPattern = { 2, 2, 1, 2, 2, 2, 1 }; 
	TArray<int> MinorPattern = { 2, 1, 2, 2, 1, 2, 2 }; 

	int ScaleNote = Rand.RandRange(0, 11);
	int PatternChoice = Rand.RandRange(0, 1);
	TArray<int> ChosenPattern = (PatternChoice == 0) ? MajorPattern : MinorPattern;

	int Note = ScaleNote;

	while (Note < 88)
	{
		NotesInCurrentScale.Add(Note);

		for (int Step : ChosenPattern)
		{
			Note += Step;
			if (Note >= 88)
				break;

			NotesInCurrentScale.Add(Note);
		}
	}
}

void UScoreGenerator::GenerateAvailableNoteTypes(const FRandomStream Rand, const FScoreData& Score)
{
	float MaxNoteDuration = PossibleNoteStartTimes.Last() + 0.25f;
	for (ENoteType NoteType : NoteTypes)
	{
		float NoteTypeDuration = UMusicInterpreterHelper::GetNoteRatio(NoteType);
		if (NoteTypeDuration <= MaxNoteDuration) AvailableNoteTypes.Add(NoteType);
	}
}

void UScoreGenerator::GeneratePossibleNoteStartTimes(const FRandomStream Rand, const FScoreData& Score)
{
	float MesureDuration = Score.NotesPerMesure * UMusicInterpreterHelper::GetNoteRatio(Score.MeasureNoteType);
	for (float i = 0; i < MesureDuration; i += 0.25f)
	{
		PossibleNoteStartTimes.Add(i);
	}
}

FMusicNote UScoreGenerator::GenerateNote(const FRandomStream Rand, const FScoreData& Score, const int32 Measure)
{
	FMusicNote Note;

	Note.StartMesure = Measure;

	Note.StartTime = PossibleNoteStartTimes[Rand.RandRange(0, PossibleNoteStartTimes.Num() - 1)];

	Note.Duration = NoteTypes[Rand.RandRange(0, NoteTypes.Num() - 1)];

	Note.Index = NotesInCurrentScale[Rand.RandRange(0, NotesInCurrentScale.Num() - 1)];

	return Note;
}


