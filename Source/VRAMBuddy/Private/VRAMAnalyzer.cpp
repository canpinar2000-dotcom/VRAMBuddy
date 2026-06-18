// Copyright 2026 Alpercan Pinar. All Rights Reserved.


#include "VRAMAnalyzer.h"
#include "Engine/Texture2D.h"
#include "Misc/MessageDialog.h"

#if WITH_EDITOR
#include "EditorUtilityLibrary.h"
#endif

// Editor - only utility that iterates over the currently selected assets and applies a small set of texture optimization heuristics to each selected `UTexture2D`.

void UVRAMAnalyzer::OptimizeSelectedTextures()
{
#if WITH_EDITOR
	TArray<UObject*> SelectedAssets = UEditorUtilityLibrary::GetSelectedAssets();
	int32 ProcessedCount = 0;

	for (UObject* Asset : SelectedAssets)
	{
		UTexture2D* Texture = Cast<UTexture2D>(Asset);
		if(Texture)
		{ 
		
			Texture->Modify();
			Texture->CompressionSettings = TextureCompressionSettings::TC_Masks;
			Texture->SRGB = false;
			if (Texture->GetSizeX() > 1024 || Texture->GetSizeY() > 1024)
			{
				Texture->MaxTextureSize = 1024;

			}
		   
			Texture->PostEditChange();
			Texture->MarkPackageDirty();
			ProcessedCount++;

		
		}
	}

	FString Message = FString::Printf(TEXT("%d Textures Optimized!"), ProcessedCount);
	FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(Message));
#endif
}
//Editor-only reporting utility that iterates over the currently selected assets, sums their reported resource size(using `GetResourceSizeBytes(EResourceSizeMode::Exclusive)`), and logs per - texture VRAM usage.After analysis a modal dialog displays the total VRAM consumption (in MB) and the number of textures analyzed.


 
void UVRAMAnalyzer::AnalyzeVRAMUsage()
{
#if WITH_EDITOR
	TArray<UObject*> SelectedAssets = UEditorUtilityLibrary::GetSelectedAssets();
	float TotalBytes = 0.0f;
	int32 TextureCount = 0;

	for (UObject* Asset : SelectedAssets)
	{
		UTexture2D* Texture = Cast<UTexture2D>(Asset);
		if (Texture)
		{
			float VRAMBytes = Texture->GetResourceSizeBytes(EResourceSizeMode::Exclusive);
			TotalBytes += VRAMBytes;
			TextureCount++;


			UE_LOG(LogTemp, Log, TEXT("Texture: %s | VRAM Usage: %.2f MB"),  *Texture->GetName(), VRAMBytes / (1024.f * 1024.f));

		}
	}

	float TotalMB = TotalBytes / (1024.f * 1024.f);
	FString ReportMessage = FString::Printf(TEXT("Analyz Complete! Total VRAM Usage: %.2f MB across %d Textures."), TotalMB, TextureCount);
	FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(ReportMessage));
#endif


}
