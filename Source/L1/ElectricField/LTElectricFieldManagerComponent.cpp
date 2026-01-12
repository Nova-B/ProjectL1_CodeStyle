// Copyright Epic Games, Inc. All Rights Reserved.

#include "LTElectricFieldManagerComponent.h"

#include "LTElectricField.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Character/LCharacter.h"
#include "GameModes/LGameState.h"
#include "System/LAssetManager.h"
#include "Net/UnrealNetwork.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(LTElectricFieldManagerComponent)

ULTElectricFieldManagerComponent::ULTElectricFieldManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;

	SetIsReplicatedByDefault(true);
}

bool ULTElectricFieldManagerComponent::CanRunServerLogic() const
{
	if (const UWorld* World = GetWorld())
	{
		const ENetMode NetMode = World->GetNetMode();
		// DedicatedServer 또는 Standalone에서만 서버 로직 실행
		return (NetMode == NM_DedicatedServer || NetMode == NM_Standalone);
	}
	return false;
}

void ULTElectricFieldManagerComponent::Initialize()
{
	if (!HasAuthority() || !CanRunServerLogic())
	{
		return;
	}

	// AssetManager에서 필요한 데이터 로드
	ULAssetManager& AssetManager = ULAssetManager::Get();

	// ElectricField Actor 클래스 로드 및 스폰
	TSubclassOf<ALTElectricField> ElectricFieldClass = AssetManager.GetElectricFieldClass();
	if (!ElectricFieldClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("ElectricFieldClass is not set in AssetManager"));
		return;
	}

	ElectricFieldActor = GetWorld()->SpawnActor<ALTElectricField>(ElectricFieldClass);
	if (!ElectricFieldActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to spawn ElectricField Actor"));
		return;
	}

	// 페이즈 데이터 로드
	CachedPhaseData = AssetManager.GetElectricFieldPhaseData();
	if (!CachedPhaseData)
	{
		UE_LOG(LogTemp, Warning, TEXT("ElectricFieldPhaseData is not set in AssetManager"));
		return;
	}

	// 데미지 GameplayEffect 클래스 로드
	CachedDamageEffectClass = AssetManager.GetElectricFieldDamageClass();

	// 초기 위치 설정
	StartPhasePosition = TargetPhasePosition = FVector(0.f, 0.f, -50.f * ElectricFieldActor->GetActorScale3D().Z);
	ElectricFieldActor->SetActorLocation(StartPhasePosition);

	// 첫 페이즈 데이터 로드
	FLTElectricFieldPhaseEntry PhaseEntry = CachedPhaseData->GetPhaseEntry(CurrentPhaseIndex);
	StartPhaseRadius = TargetPhaseRadius = PhaseEntry.TargetRadius;

	// 스케일 설정 (반경 50 기준)
	float Scale = StartPhaseRadius / 50.f;
	ElectricFieldActor->SetActorScale3D(FVector(Scale, Scale, ElectricFieldActor->GetActorScale3D().Z));

	// 다음 페이즈 설정
	SetupNextElectricFieldPhase();
}

void ULTElectricFieldManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!HasAuthority() || !CanRunServerLogic())
	{
		return;
	}

	if (!IsValid(ElectricFieldActor))
	{
		RemoveAllDamageEffects();
		return;
	}

	// 상태별 처리
	if (CurrentPhaseState == ELTElectricFieldState::Break)
	{
		// Break 상태: 대기 시간
		RemainTime -= DeltaTime;

		if (RemainTime < 0.f)
		{
			RemainTime = CurrentPhaseEntry.NoticeTime;
			CurrentPhaseState = ELTElectricFieldState::Notice;
		}
	}
	else if (CurrentPhaseState == ELTElectricFieldState::Notice)
	{
		// Notice 상태: 다음 자기장 위치 표시
		bShouldShow = true;
		RemainTime -= DeltaTime;

		if (RemainTime < 0.f)
		{
			RemainTime = CurrentPhaseEntry.ShrinkTime;
			CurrentPhaseState = ELTElectricFieldState::Shrink;
		}
	}
	else if (CurrentPhaseState == ELTElectricFieldState::Shrink)
	{
		// Shrink 상태: 자기장 축소 진행
		RemainTime -= DeltaTime;

		if (RemainTime > 0.f)
		{
			// Lerp를 사용한 부드러운 축소
			float Alpha = 1.f - (RemainTime / CurrentPhaseEntry.ShrinkTime);

			// 위치 보간
			FVector Position = FMath::Lerp(StartPhasePosition, TargetPhasePosition, Alpha);
			ElectricFieldActor->SetActorLocation(Position);

			// 반경 보간
			float Radius = FMath::Lerp(StartPhaseRadius, TargetPhaseRadius, Alpha);
			float Scale = Radius / 50.f;
			ElectricFieldActor->SetActorScale3D(FVector(Scale, Scale, ElectricFieldActor->GetActorScale3D().Z));
		}
		else
		{
			// 축소 완료
			bShouldShow = false;
			CurrentPhaseState = SetupNextElectricFieldPhase() ? ELTElectricFieldState::Break : ELTElectricFieldState::End;
		}
	}

	// 플레이어 데미지 처리
	if (CurrentPhaseState != ELTElectricFieldState::End)
	{
		ProcessPlayerDamage();
	}

	// 남은 시간 업데이트 (리플리케이트됨)
	RemainTimeSeconds = FMath::RoundToInt(FMath::Max(0.f, RemainTime));
}

void ULTElectricFieldManagerComponent::ProcessPlayerDamage()
{
	if (!IsValid(ElectricFieldActor) || !CachedDamageEffectClass)
	{
		return;
	}

	for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		APlayerController* PlayerController = Iterator->Get();
		if (PlayerController && PlayerController->PlayerState)
		{
			if (ALCharacter* Character = Cast<ALCharacter>(PlayerController->GetPawn()))
			{
				if (UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Character))
				{
					// 2D 거리 계산 (Z축 무시)
					float Length = (FVector2D(Character->GetActorLocation()) -
								   FVector2D(ElectricFieldActor->GetActorLocation())).Length();

					// 현재 자기장 반경
					float CurrentRadius = ElectricFieldActor->GetActorScale3D().X * 50.f;

					// 자기장 외부 판정
					if (Length > CurrentRadius)
					{
						// 처음 외부로 나간 경우
						if (!OutsideCharacters.Contains(Character))
						{
							// GameplayEffect 스펙 생성 및 적용
							FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(
								CachedDamageEffectClass, 1.0f, ASC->MakeEffectContext());

							if (SpecHandle.IsValid())
							{
								FActiveGameplayEffectHandle Handle = ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
								OutsideCharacters.Add(Character, Handle);
							}
						}
					}
					else
					{
						// 자기장 내부로 들어온 경우
						if (FActiveGameplayEffectHandle* HandlePtr = OutsideCharacters.Find(Character))
						{
							// 데미지 이펙트 제거
							ASC->RemoveActiveGameplayEffect(*HandlePtr);
							OutsideCharacters.Remove(Character);
						}
					}
				}
				else
				{
					OutsideCharacters.Remove(Character);
				}
			}
		}
	}
}

void ULTElectricFieldManagerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, bShouldShow);
	DOREPLIFETIME(ThisClass, TargetPhaseRadius);
	DOREPLIFETIME(ThisClass, TargetPhasePosition);
	DOREPLIFETIME(ThisClass, RemainTimeSeconds);
}

bool ULTElectricFieldManagerComponent::SetupNextElectricFieldPhase()
{
	if (!HasAuthority() || !CanRunServerLogic())
	{
		return false;
	}

	if (!CachedPhaseData)
	{
		return false;
	}

	CurrentPhaseIndex++;

	// 페이즈 데이터 검증
	if (!CachedPhaseData->IsValidPhaseIndex(CurrentPhaseIndex))
	{
		return false;
	}

	// 페이즈 엔트리 로드
	CurrentPhaseEntry = CachedPhaseData->GetPhaseEntry(CurrentPhaseIndex);
	RemainTime = CurrentPhaseEntry.BreakTime;

	// 반경 설정
	StartPhaseRadius = TargetPhaseRadius;
	TargetPhaseRadius = CurrentPhaseEntry.TargetRadius;

	// 2페이즈 이후부터는 랜덤 위치로 이동
	if (CurrentPhaseIndex > 1)
	{
		// 랜덤 방향 생성
		FVector RandDirection = FMath::VRand();
		RandDirection = FVector(RandDirection.X, RandDirection.Y, 0.f).GetSafeNormal();

		// 이동 가능한 최대 거리 계산
		float MaxLength = StartPhaseRadius - TargetPhaseRadius;
		float RandLength = FMath::RandRange(0.f, FMath::Max(0.f, MaxLength));

		// 새로운 중심점 설정
		StartPhasePosition = TargetPhasePosition;
		TargetPhasePosition = StartPhasePosition + (RandDirection * RandLength);
	}

	return true;
}

void ULTElectricFieldManagerComponent::RemoveAllDamageEffects()
{
	if (!HasAuthority() || !CanRunServerLogic())
	{
		return;
	}

	if (OutsideCharacters.Num() <= 0)
	{
		return;
	}

	for (auto& OutsideCharacter : OutsideCharacters)
	{
		if (ALCharacter* Character = OutsideCharacter.Key.Get())
		{
			if (UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Character))
			{
				ASC->RemoveActiveGameplayEffect(OutsideCharacter.Value);
			}
		}
	}
	OutsideCharacters.Reset();
}
