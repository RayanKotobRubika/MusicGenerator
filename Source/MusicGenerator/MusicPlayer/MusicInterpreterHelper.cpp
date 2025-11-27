#include "MusicInterpreterHelper.h"

float UMusicInterpreterHelper::GetNoteRatio(const ENoteType Type)
{
	switch(Type)
	{
		case ENoteType::Whole:     return 4.f;
		case ENoteType::Half:      return 2.f;
		case ENoteType::Quarter:   return 1.f;
		case ENoteType::Eighth:    return 0.5f;
		case ENoteType::Sixteenth: return 0.25f;
	}
	return 1.f;
}

float UMusicInterpreterHelper::GetBeatDurationSeconds(const FScoreData& ScoreData)
{
	return 60.f / ScoreData.Bpm;
}

float UMusicInterpreterHelper::GetQuarterDurationSeconds(const FScoreData& ScoreData)
{
	return GetBeatDurationSeconds(ScoreData) * (1 / GetNoteRatio(ScoreData.BpmNoteType));
}

float UMusicInterpreterHelper::GetNoteDurationSeconds(const ENoteType Note, const FScoreData& ScoreData)
{
	return GetQuarterDurationSeconds(ScoreData) * GetNoteRatio(Note);
}

float UMusicInterpreterHelper::GetMeasureDurationSeconds(const FScoreData& ScoreData)
{
	return ScoreData.NotesPerMesure * GetNoteDurationSeconds(ScoreData.MeasureNoteType, ScoreData);
}

FPlayableNote UMusicInterpreterHelper::ConvertToPlayable(const FMusicNote& MusicNote, const FScoreData& ScoreData)
{
	FPlayableNote Playable;

	Playable.Index = MusicNote.Index;

	const float BeatDuration = GetBeatDurationSeconds(ScoreData);
	const float MeasureDuration = BeatDuration * ScoreData.NotesPerMesure;

	const float ClampedStartTimeBeats = FMath::Clamp(
		MusicNote.StartTime,
		0.0f,
		static_cast<float>(ScoreData.NotesPerMesure)
	);

	const float StartMeasureTime = MusicNote.StartMesure * MeasureDuration;
	const float StartInsideMeasure = ClampedStartTimeBeats * BeatDuration;

	Playable.StartTime = StartMeasureTime + StartInsideMeasure;

	const float NoteDuration = GetNoteDurationSeconds(MusicNote.Duration, ScoreData);

	Playable.EndTime = Playable.StartTime + NoteDuration;

	return Playable;
}
