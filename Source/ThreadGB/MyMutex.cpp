// Fill out your copyright notice in the Description page of Project Settings.


#include "MyMutex.h"
#include <random>
//need for build receiver
#include "MessageEndpointBuilder.h"
//for ScopeLock
#include "Misc/ScopeTryLock.h"
#include "MyGameModeBase.h"

FMyMutex::FMyMutex(FColor Color, AMyGameModeBase* OwnerActor, bool bIsSecondMode)
{
	ThreadColor = Color;
	GameMode_Ref = OwnerActor;
	bIsGenerateSecondName = bIsSecondMode;

	//IMessageBus sender init
	SenderEndpoint = FMessageEndpoint::Builder("Sender_Mutex_Runnable").Build();
}

FMyMutex::~FMyMutex()
{
}

uint32 FMyMutex::Run()
{
	TArray<FString> VowelLetter{"a", "e", "i", "o", "u", "y"};
	TArray<FString> ConsonantLetter{"b", "c", "d", "f", "g", "h", "j", "k", "l", "m", "n", "p", "q", "r", "s", "t", "v", "w", "x", "z"};

	while (!bIsStopNameGenerator)
	{
		FString Result;
		bool bIsStartWithVowel = false;

		if(GetRandom(1, 4) <= 2)
			bIsStartWithVowel = true;

		int8 RandomSizeName;
		if (bIsGenerateSecondName)
		{
			RandomSizeName = GetRandom(5, 8);
		}
		else
		{
			RandomSizeName = GetRandom(3, 5);
		}


		for (int8 j = 0; j < RandomSizeName; j++)
		{
			bool FlipFlop = false;
			if (j % 2)
				FlipFlop = true;

			if (bIsStartWithVowel)
			{
				if (FlipFlop)
					Result.Append(VowelLetter[GetRandom(0, VowelLetter.Num() - 1)]);
				else
					Result.Append(ConsonantLetter[GetRandom(0, ConsonantLetter.Num() - 1)]);
			}
			else
			{
				if (FlipFlop)
					Result.Append(ConsonantLetter[GetRandom(0, ConsonantLetter.Num() - 1)]);
				else
					Result.Append(VowelLetter[GetRandom(0, VowelLetter.Num() - 1)]);
			}
		}

		FPlatformProcess::Sleep(1.88f);
		if (!bIsGenerateSecondName)
		{
			GameMode_Ref->FirstNameMutex.Lock();
			GameMode_Ref->FirstNames.Add(Result);//
			GameMode_Ref->FirstNameMutex.Unlock();
			
		}
		else
		{
			GameMode_Ref->SecondNameMutex.Lock();
			GameMode_Ref->SecondNames.Enqueue(Result);
			GameMode_Ref->SecondNameMutex.Unlock();
		}

		//IMessageBus send
		if(SenderEndpoint.IsValid())
			SenderEndpoint->Publish<FBusStructMessage_NameGenerator>( new FBusStructMessage_NameGenerator(bIsGenerateSecondName,Result));														
	}
	
	return 0;
}

void FMyMutex::Stop()
{
	bIsStopNameGenerator = true;
}

void FMyMutex::Exit()
{
	if (SenderEndpoint.IsValid())
		SenderEndpoint.Reset();
	
	GameMode_Ref = nullptr;
}

int8 FMyMutex::GetRandom(int8 min, int8 max)
{
	static thread_local std::mt19937 generator;
	std::uniform_int_distribution<int> distribution(min,max);
	return distribution(generator);
}
