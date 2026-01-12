// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapons/LGameplayAbility_RangedWeapon.h"
#include "LRangedWeaponInstance.h"
#include "Physics/LCollisionChannels.h"
#include "AbilitySystem/LGameplayAbilityTargetData_SingleTargetHit.h"
#include "AbilitySystemComponent.h"

#include "LLogChannels.h"

ULGameplayAbility_RangedWeapon::ULGameplayAbility_RangedWeapon(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

ULRangedWeaponInstance* ULGameplayAbility_RangedWeapon::GetWeaponInstance() const
{
	//ULEquipmentInstance 반환 값을 캐스팅해서 반환
	return Cast<ULRangedWeaponInstance>(GetAssociatedEquipment());
}

int32 ULGameplayAbility_RangedWeapon::FindFirstPawnHitResult(const TArray<FHitResult>& HitResults)
{
	for (int32 Idx = 0; Idx < HitResults.Num(); ++Idx)
	{
		const FHitResult& CurHitResult = HitResults[Idx];
		if (CurHitResult.HitObjectHandle.DoesRepresentClass(APawn::StaticClass()))
		{
			// If we hit a pawn, we're good
			return Idx;
		}
		else
		{
			//만약 캐릭터가 착용하고 있는 장비에 맞을 수 있으므로 Parent Actor확인
			//But. 장비가 Pawn에 Attach되어 있지 않은 경우 문제가 발생할 수 있는 코드
			AActor* HitActor = CurHitResult.HitObjectHandle.FetchActor();
			//FetchActor() -> 지연 해제 방식으로 UPrmitiveComponent* 같은 것을 가리키고 있을 때 가능하면 해당 컴포넌트의 액터를 반환한다.
			//지연 해제 : 필요할 때까지 실제로 찾거나 생성하지 않고 미뤄두는 방식을 의미
			//택배가 도착하기 전까지는 주소와 주문 번호만 들고 있다가, 실제로 필요한 순간에만 창고에서 물건을 꺼내온다.
			if ((HitActor != nullptr) && (HitActor->GetAttachParentActor() != nullptr) && (Cast<APawn>(HitActor->GetAttachParentActor()) != nullptr))
			{
				// If we hit something attached to a pawn, we're good
				return Idx;
			}
		}
	}

	return INDEX_NONE;
}

FHitResult ULGameplayAbility_RangedWeapon::WeaponTrace(const FVector& StartTrace, const FVector& EndTrace, float SweepRadius, bool bIsSimulated, OUT TArray<FHitResult>& OutHitResults) const
{
	TArray<FHitResult> HitResults;
	//스킬 사용한 본인은 IgnoreActor로 추가
	FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(WeaponTrace), false, GetAvatarActorFromActorInfo());
	TraceParams.bReturnPhysicalMaterial = true;
	//스킬 사용한 본인 캐릭터가 착용하고 있는 장비는 TraceIgnoreActor로 추가
	AddAdditionalTraceIgnoreActors(TraceParams);

	const ECollisionChannel TraceChannel = DetermineTraceChannel(TraceParams, bIsSimulated);

	if (SweepRadius > 0.0f)
	{
		GetWorld()->SweepMultiByChannel(HitResults, StartTrace, EndTrace, FQuat::Identity, TraceChannel, FCollisionShape::MakeSphere(SweepRadius), TraceParams);
	}
	else
	{
		GetWorld()->LineTraceMultiByChannel(HitResults, StartTrace, EndTrace, TraceChannel, TraceParams);
	}

	FHitResult Hit(ForceInit);
	if (HitResults.Num() > 0)
	{
		// Filter the output list to prevent multiple hits on the same actor;
		// this is to prevent a single bullet dealing damage multiple times to
		// a single actor if using an overlap trace
		for (FHitResult& CurHitResult : HitResults)
		{
			auto Pred = [&CurHitResult](const FHitResult& Other)
				{
					return Other.HitObjectHandle == CurHitResult.HitObjectHandle;
				};

			if (!OutHitResults.ContainsByPredicate(Pred))
			{
				//Handle 값끼리 서로 중복되지 않으면 다른 액터
				OutHitResults.Add(CurHitResult);
			}
		}

		Hit = OutHitResults.Last();
	}
	else
	{
		//안맞은 경우
		Hit.TraceStart = StartTrace;
		Hit.TraceEnd = EndTrace;
	}

	return Hit;
}

FHitResult ULGameplayAbility_RangedWeapon::DoSingleBulletTrace(const FVector& StartTrace, const FVector& EndTrace, float SweepRadius, bool bIsSimulated, OUT TArray<FHitResult>& OutHits) const
{
	FHitResult Impact;

	// Trace and process instant hit if something was hit
	// First trace without using sweep radius
	if (FindFirstPawnHitResult(OutHits) == INDEX_NONE)
	{
		//최적화 중 하나
		//Sweep Trace가 비용이 크므로, 일단 LineTrace로 시도
		Impact = WeaponTrace(StartTrace, EndTrace, /*SweepRadius=*/ 0.0f, bIsSimulated, /*out*/ OutHits);
	}

	if (FindFirstPawnHitResult(OutHits) == INDEX_NONE)
	{
		// If this weapon didn't hit anything with a line trace and supports a sweep radius, try that
		if (SweepRadius > 0.0f)
		{
			TArray<FHitResult> SweepHits;
			Impact = WeaponTrace(StartTrace, EndTrace, SweepRadius, bIsSimulated, /*out*/ SweepHits);

			// If the trace with sweep radius enabled hit a pawn, check if we should use its hit results
			const int32 FirstPawnIdx = FindFirstPawnHitResult(SweepHits);
			if (SweepHits.IsValidIndex(FirstPawnIdx))
			{
				// If we had a blocking hit in our line trace that occurs in SweepHits before our
				// hit pawn, we should just use our initial hit results since the Pawn hit should be blocked
				bool bUseSweepHits = true;
				for (int32 Idx = 0; Idx < FirstPawnIdx; ++Idx)
				{
					const FHitResult& CurHitResult = SweepHits[Idx];

					auto Pred = [&CurHitResult](const FHitResult& Other)
						{
							return Other.HitObjectHandle == CurHitResult.HitObjectHandle;
						};
					if (CurHitResult.bBlockingHit && OutHits.ContainsByPredicate(Pred))
					{
						//Trace 중복 체크
						bUseSweepHits = false;
						break;
					}
				}

				if (bUseSweepHits)
				{
					OutHits = SweepHits;
				}
			}
		}
	}

	return Impact;
}

void ULGameplayAbility_RangedWeapon::TraceBulletsInCartridge(const FRangedWeaponFiringInput& InputData, OUT TArray<FHitResult>& OutHits)
{
	ULRangedWeaponInstance* WeaponData = InputData.WeaponData;
	check(WeaponData);

	//const int32 BulletsPerCartridge = WeaponData->GetBulletsPerCartridge();

	const FVector BulletDir = InputData.AimDir;
	const FVector EndTrace = InputData.StartTrace + InputData.AimDir * WeaponData->GetMaxDamageRange();

	FVector HitLocation = EndTrace;

	TArray<FHitResult> AllImpacts;
	//Lyra에서는 샷건 같이 여러발인 경우가 있으므로
	//DoSingleBulletTrace를 for문으로 돌림.
	FHitResult Impact = DoSingleBulletTrace(InputData.StartTrace, EndTrace, WeaponData->GetBulletTraceSweepRadius(), false, /*out*/ AllImpacts);

	//Pawn피격 대응
	const AActor* HitActor = Impact.GetActor();
	if (IsValid(HitActor))
	{
		if (AllImpacts.Num() > 0)
		{
			OutHits.Append(AllImpacts);
		}

		HitLocation = Impact.ImpactPoint;
	}

	// Outhits에 적어도 하나는 존재하도록 값을 추가
	// 벽 피격 대응
	if (OutHits.Num() == 0)
	{
		if (!Impact.bBlockingHit)
		{
			Impact.Location = EndTrace;
			Impact.ImpactPoint = EndTrace;
		}

		OutHits.Add(Impact);
	}
}

void ULGameplayAbility_RangedWeapon::AddAdditionalTraceIgnoreActors(FCollisionQueryParams& TraceParams) const
{
	// 캐릭터가 착용하고 있는 장비 등의 actor를 모두 찾아 반환 -> Trace시 IgnoreActor로 추가
	if (AActor* Avatar = GetAvatarActorFromActorInfo())
	{
		// Ignore any actors attached to the avatar doing the shooting
		TArray<AActor*> AttachedActors;
		//GetAttachedActors는 끝까지 내려간다.
		//FindFirstPawnHitResult 메서드에서 ParentActor를 한 번만 찾는 것에서 문제가 발생할 수 있는 코드
		Avatar->GetAttachedActors(/*out*/ AttachedActors);
		TraceParams.AddIgnoredActors(AttachedActors);
	}
}

ECollisionChannel ULGameplayAbility_RangedWeapon::DetermineTraceChannel(FCollisionQueryParams& TraceParams, bool bIsSimulated) const
{
	return L_TraceChannel_Weapon;
}

void ULGameplayAbility_RangedWeapon::PerformLocalTargeting(OUT TArray<FHitResult>& OutHits)
{
	APawn* const AvatarPawn = Cast<APawn>(GetAvatarActorFromActorInfo());

	ULRangedWeaponInstance* WeaponData = GetWeaponInstance();
	if (AvatarPawn && AvatarPawn->IsLocallyControlled() && WeaponData)
	{
		FRangedWeaponFiringInput InputData;
		InputData.WeaponData = WeaponData;
		InputData.bCanPlayBulletFX = true;//(AvatarPawn->GetNetMode() != NM_DedicatedServer);

		//@TODO: Should do more complicated logic here when the player is close to a wall, etc...
		const FTransform TargetTransform = GetTargetingTransform(AvatarPawn, ELAbilityTargetingSource::CameraTowardsFocus);
		InputData.AimDir = TargetTransform.GetUnitAxis(EAxis::X); //(1,0,0)
		InputData.StartTrace = TargetTransform.GetTranslation();

		InputData.EndAim = InputData.StartTrace + InputData.AimDir * WeaponData->GetMaxDamageRange();

#if 0
		static float DebugThickness = 2.0f;
		DrawDebugLine(GetWorld(), InputData.StartTrace, InputData.StartTrace + (InputData.AimDir * 100.0f), FColor::Yellow, false, 1.0f, 0, DebugThickness);
#endif

		TraceBulletsInCartridge(InputData, /*out*/ OutHits);
	}
}

FVector ULGameplayAbility_RangedWeapon::GetWeaponTargetingSourceLocation() const
{
	//그냥 Pawn의 위치를 반환하고 있다. TODO 내용은 아직 Lyra에서도 미반영된 부분
	//원래는 총구 위치를 반환해도 될 듯 한데.

	// Use Pawn's location as a base
	APawn* const AvatarPawn = Cast<APawn>(GetAvatarActorFromActorInfo());
	check(AvatarPawn);

	const FVector SourceLoc = AvatarPawn->GetActorLocation();
	const FQuat SourceRot = AvatarPawn->GetActorQuat();

	FVector TargetingSourceLocation = SourceLoc;

	//@TODO: Add an offset from the weapon instance and adjust based on pawn crouch/aiming/etc...

	return TargetingSourceLocation;
}

FTransform ULGameplayAbility_RangedWeapon::GetTargetingTransform(APawn* SourcePawn, ELAbilityTargetingSource Source) const
{
	//Lyra에서 ELAbilityTargetingSource::CameraTowardsFocus 로직만 추출함

	check(SourcePawn);
	AController* SourcePawnController = SourcePawn->GetController();

	const FVector ActorLoc = SourcePawn->GetActorLocation();
	FQuat AimQuat = SourcePawn->GetActorQuat();
	AController* Controller = SourcePawn->Controller;
	check(Controller);
	//FVector SourceLoc;

	//FocalDistance->magic number : 큰 숫자
	double FocalDistance = 1024.0f;
	FVector FocalLoc;

	FVector CamLoc;
	FRotator CamRot;
	bool bFoundFocus = false;

	APlayerController* PC = Cast<APlayerController>(Controller);
	check(PC);

	PC->GetPlayerViewPoint(/*out*/ CamLoc, /*out*/ CamRot);

	// Determine initial focal point to 
	FVector AimDir = CamRot.Vector().GetSafeNormal();
	FocalLoc = CamLoc + (AimDir * FocalDistance);

	const FVector WeaponLoc = GetWeaponTargetingSourceLocation();
	FVector FinalCamLoc = FocalLoc + (((WeaponLoc - FocalLoc) | AimDir) * AimDir);

#if 0
	DrawDebugPoint(GetWorld(), WeaponLoc, 10.0f, FColor::Red, false, 60.0f);

	DrawDebugPoint(GetWorld(), CamLoc, 10.0f, FColor::Yellow, false, 60.0f);

	DrawDebugPoint(GetWorld(), FinalCamLoc, 10.0f, FColor::Magenta, false, 60.0f);

	DrawDebugLine(GetWorld(), FocalLoc, WeaponLoc, FColor::Yellow, false, 60.0f, 0, 2.0f);

	//aimdir
	DrawDebugLine(GetWorld(), CamLoc, FocalLoc, FColor::Blue, false, 60.0f, 0, 2.0f);

	DrawDebugLine(GetWorld(), WeaponLoc, FinalCamLoc, FColor::Red, false, 60.0f, 0, 2.0f);
#endif

	return FTransform(CamRot, FinalCamLoc);
}

void ULGameplayAbility_RangedWeapon::OnTargetDataReadyCallback(const FGameplayAbilityTargetDataHandle& InData, FGameplayTag ApplicationTag)
{
	UAbilitySystemComponent* MyAbilityComponent = CurrentActorInfo->AbilitySystemComponent.Get();
	check(MyAbilityComponent);

	// See if we still have ammo
	
	if (const FGameplayAbilitySpec* AbilitySpec = MyAbilityComponent->FindAbilitySpecFromHandle(CurrentSpecHandle))
	{
		// 오른값 참조로 InData값을 Local로 가져옴
		FGameplayAbilityTargetDataHandle LocalTargetDataHandle(MoveTemp(const_cast<FGameplayAbilityTargetDataHandle&>(InData)));
		
		//CommitAbility에서는 GameplayEffect를 처리(현재는 로직 없음)
		if (CommitAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo))
		{
			//OnRangeWeaponTargetDataReady BP노드 호출
			// 추후 이곳에서 GameplayCueNotify가 처리될 에정(현재는 처리되지 않음)
			// Let the blueprint do stuff like apply effects to the targets
			OnRangedWeaponTargetDataReady(LocalTargetDataHandle);
		}
		else
		{
			K2_EndAbility();
		}
	}
}

void ULGameplayAbility_RangedWeapon::StartRangedWeaponTargeting()
{
	//ActorInfo는 AbilitysystemComponent::GiveAbility -> UGameplayAbility::OnGiveAbility -> SetCurrentActorInfo에서 설정됨
	check(CurrentActorInfo);

	AActor* AvatarActor = CurrentActorInfo->AvatarActor.Get();
	check(AvatarActor);

	UAbilitySystemComponent* MyAbilityComponent = CurrentActorInfo->AbilitySystemComponent.Get();
	check(MyAbilityComponent);

	/** Lyra에서는 샷건 처리도 포함되어 있으나 현재 코드에서는 권총 로직으로만 간단화해서 반영 **/

	TArray<FHitResult> FoundHits;
	//총알 궤적 계산. 피격 대상(Pawn, 벽)들을 반환
	PerformLocalTargeting(/*out*/ FoundHits);

	//서버와 클라이언트 간 Ability 공유 데이터
	FGameplayAbilityTargetDataHandle TargetData;
	TargetData.UniqueId = 0;

	if (FoundHits.Num() > 0)
	{
		//카트리지는 탄약으로 생각하면 됨. 권총은 1발이므로 1로 설정, 샷건은 N발이므로 N로 설정
		const int32 CartridgeID = FMath::Rand();

		for (const FHitResult& FoundHit : FoundHits)
		{
			FLGameplayAbilityTargetData_SingleTargetHit* NewTargetData = new FLGameplayAbilityTargetData_SingleTargetHit();
			NewTargetData->HitResult = FoundHit;
			NewTargetData->CartridgeID = CartridgeID;

			TargetData.Add(NewTargetData);
		}
	}

	OnTargetDataReadyCallback(TargetData, FGameplayTag());
}
