// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShipInfoWidget.h"
#include "ShipController.h"
#include "OceanPlayerController.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Button.h"
#include "Components/Spacer.h"

void UShipInfoWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UShipInfoWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// Update ship data every frame if we have a ship controller
	if (ShipController)
	{
		UpdateShipData();
	}
}

void UShipInfoWidget::SetShipController(AShipController* InShipController)
{
	ShipController = InShipController;

	if (ShipController)
	{
		UpdateShipData();
	}
}

TSharedRef<SWidget> UShipInfoWidget::RebuildWidget()
{
	// Create root canvas panel
	UCanvasPanel* RootCanvas = NewObject<UCanvasPanel>(this);

	// Create main border with shadow effect (outer border)
	UBorder* ShadowBorder = NewObject<UBorder>(this);
	ShadowBorder->SetBrushColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.5f));
	ShadowBorder->SetPadding(FMargin(0.0f));

	// Create main background border
	UBorder* BackgroundBorder = NewObject<UBorder>(this);
	BackgroundBorder->SetBrushColor(FLinearColor(0.05f, 0.05f, 0.08f, 0.95f)); // Dark background
	BackgroundBorder->SetPadding(FMargin(0.0f));

	// Main vertical box
	UVerticalBox* MainBox = NewObject<UVerticalBox>(this);

	// ========== Title Bar ==========
	UBorder* TitleBarBorder = NewObject<UBorder>(this);
	TitleBarBorder->SetBrushColor(FLinearColor(0.1f, 0.2f, 0.4f, 1.0f)); // Deep blue
	TitleBarBorder->SetPadding(FMargin(24.0f, 18.0f)); // 1.2x larger padding

	UHorizontalBox* TitleBarBox = NewObject<UHorizontalBox>(this);

	// Title icon
	UTextBlock* TitleIcon = NewObject<UTextBlock>(this);
	TitleIcon->SetText(FText::FromString(TEXT("● ")));
	FSlateFontInfo TitleIconFont = FCoreStyle::GetDefaultFontStyle("Bold", 26); // 1.2x larger
	TitleIcon->SetFont(TitleIconFont);
	TitleIcon->SetColorAndOpacity(FLinearColor(0.3f, 0.8f, 1.0f, 1.0f)); // Cyan
	TitleBarBox->AddChildToHorizontalBox(TitleIcon);

	// Title text
	UTextBlock* TitleText = NewObject<UTextBlock>(this);
	TitleText->SetText(FText::FromString(TEXT("船舶信息")));
	FSlateFontInfo TitleFont = FCoreStyle::GetDefaultFontStyle("Bold", 26); // 1.2x larger
	TitleText->SetFont(TitleFont);
	TitleText->SetColorAndOpacity(FLinearColor::White);
	UHorizontalBoxSlot* TitleSlot = Cast<UHorizontalBoxSlot>(TitleBarBox->AddChildToHorizontalBox(TitleText));
	if (TitleSlot)
	{
		TitleSlot->SetHorizontalAlignment(HAlign_Left);
		TitleSlot->SetVerticalAlignment(VAlign_Center);
		TitleSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	}

	// Close button
	CloseButton = NewObject<UButton>(this);
	CloseButton->SetBackgroundColor(FLinearColor(0.8f, 0.2f, 0.2f, 0.8f)); // Red
	UTextBlock* CloseButtonText = NewObject<UTextBlock>(this);
	CloseButtonText->SetText(FText::FromString(TEXT("✕")));
	FSlateFontInfo CloseFont = FCoreStyle::GetDefaultFontStyle("Bold", 24); // 1.2x larger
	CloseButtonText->SetFont(CloseFont);
	CloseButtonText->SetColorAndOpacity(FLinearColor::White);
	CloseButton->AddChild(CloseButtonText);
	CloseButton->OnClicked.AddDynamic(this, &UShipInfoWidget::OnCloseButtonClicked);

	UHorizontalBoxSlot* CloseSlot = Cast<UHorizontalBoxSlot>(TitleBarBox->AddChildToHorizontalBox(CloseButton));
	if (CloseSlot)
	{
		CloseSlot->SetSize(FSlateChildSize(ESlateSizeRule::Automatic));
		CloseSlot->SetHorizontalAlignment(HAlign_Right);
		CloseSlot->SetVerticalAlignment(VAlign_Center);
		CloseSlot->SetPadding(FMargin(12.0f, 0.0f, 0.0f, 0.0f)); // 1.2x larger padding
	}

	TitleBarBorder->AddChild(TitleBarBox);
	MainBox->AddChildToVerticalBox(TitleBarBorder);

	// ========== Content Area ==========
	UVerticalBox* ContentBox = NewObject<UVerticalBox>(this);
	UVerticalBoxSlot* ContentSlot = Cast<UVerticalBoxSlot>(MainBox->AddChildToVerticalBox(ContentBox));
	if (ContentSlot)
	{
		ContentSlot->SetPadding(FMargin(24.0f, 18.0f, 24.0f, 24.0f)); // 1.2x larger padding
	}

	// Helper lambda to create section title
	auto CreateSectionTitle = [this, ContentBox](const FString& Title)
	{
		UTextBlock* SectionTitle = NewObject<UTextBlock>(this);
		SectionTitle->SetText(FText::FromString(Title));
		FSlateFontInfo SectionFont = FCoreStyle::GetDefaultFontStyle("Bold", 19); // 1.2x larger
		SectionTitle->SetFont(SectionFont);
		SectionTitle->SetColorAndOpacity(FLinearColor(0.5f, 0.7f, 1.0f, 1.0f)); // Light blue
		UVerticalBoxSlot* SectionSlot = Cast<UVerticalBoxSlot>(ContentBox->AddChildToVerticalBox(SectionTitle));
		if (SectionSlot)
		{
			SectionSlot->SetPadding(FMargin(0.0f, 12.0f, 0.0f, 10.0f)); // 1.2x larger padding
		}
	};

	// Helper lambda to create a row with label and value
	auto CreateInfoRow = [this, ContentBox](const FString& Icon, const FString& Label, UTextBlock*& OutTextBlock, const FLinearColor& ValueColor = FLinearColor::White)
	{
		UHorizontalBox* Row = NewObject<UHorizontalBox>(this);

		// Icon
		UTextBlock* IconText = NewObject<UTextBlock>(this);
		IconText->SetText(FText::FromString(Icon));
		FSlateFontInfo IconFont = FCoreStyle::GetDefaultFontStyle("Regular", 19); // 1.2x larger
		IconText->SetFont(IconFont);
		IconText->SetColorAndOpacity(FLinearColor(0.6f, 0.6f, 0.6f, 1.0f));
		UHorizontalBoxSlot* IconSlot = Cast<UHorizontalBoxSlot>(Row->AddChildToHorizontalBox(IconText));
		if (IconSlot)
		{
			IconSlot->SetSize(FSlateChildSize(ESlateSizeRule::Automatic));
			IconSlot->SetPadding(FMargin(0.0f, 0.0f, 6.0f, 0.0f)); // 1.2x larger padding
		}

		// Label
		UTextBlock* LabelText = NewObject<UTextBlock>(this);
		LabelText->SetText(FText::FromString(Label));
		FSlateFontInfo LabelFont = FCoreStyle::GetDefaultFontStyle("Regular", 19); // 1.2x larger
		LabelText->SetFont(LabelFont);
		LabelText->SetColorAndOpacity(FLinearColor(0.7f, 0.7f, 0.7f, 1.0f));
		UHorizontalBoxSlot* LabelSlot = Cast<UHorizontalBoxSlot>(Row->AddChildToHorizontalBox(LabelText));
		if (LabelSlot)
		{
			LabelSlot->SetSize(FSlateChildSize(ESlateSizeRule::Automatic));
			LabelSlot->SetPadding(FMargin(0.0f, 0.0f, 12.0f, 0.0f)); // 1.2x larger padding
		}

		// Value
		OutTextBlock = NewObject<UTextBlock>(this);
		OutTextBlock->SetText(FText::FromString(TEXT("-")));
		FSlateFontInfo ValueFont = FCoreStyle::GetDefaultFontStyle("Bold", 19); // 1.2x larger
		OutTextBlock->SetFont(ValueFont);
		OutTextBlock->SetColorAndOpacity(ValueColor);
		UHorizontalBoxSlot* ValueSlot = Cast<UHorizontalBoxSlot>(Row->AddChildToHorizontalBox(OutTextBlock));
		if (ValueSlot)
		{
			ValueSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
			ValueSlot->SetHorizontalAlignment(HAlign_Left);
		}

		UVerticalBoxSlot* RowSlot = Cast<UVerticalBoxSlot>(ContentBox->AddChildToVerticalBox(Row));
		if (RowSlot)
		{
			RowSlot->SetPadding(FMargin(0.0f, 6.0f, 0.0f, 6.0f)); // 1.2x larger padding
		}
	};

	// Helper lambda to create divider
	auto CreateDivider = [this, ContentBox]()
	{
		UBorder* Divider = NewObject<UBorder>(this);
		Divider->SetBrushColor(FLinearColor(0.2f, 0.2f, 0.3f, 1.0f));
		Divider->SetPadding(FMargin(0.0f, 1.0f)); // Slightly thicker divider

		UVerticalBoxSlot* DividerSlot = Cast<UVerticalBoxSlot>(ContentBox->AddChildToVerticalBox(Divider));
		if (DividerSlot)
		{
			DividerSlot->SetSize(FSlateChildSize(ESlateSizeRule::Automatic));
			DividerSlot->SetPadding(FMargin(0.0f, 14.0f, 0.0f, 6.0f)); // 1.2x larger padding
		}
	};

	// ========== Identification Section ==========
	CreateSectionTitle(TEXT("识别信息"));
	CreateInfoRow(TEXT("◆"), TEXT("MMSI"), MMSIText, FLinearColor(1.0f, 1.0f, 0.5f, 1.0f)); // Yellow

	CreateDivider();

	// ========== Motion Parameters Section ==========
	CreateSectionTitle(TEXT("运动参数"));
	CreateInfoRow(TEXT("►"), TEXT("速度"), SOGText, FLinearColor(0.3f, 1.0f, 0.3f, 1.0f)); // Green
	CreateInfoRow(TEXT("►"), TEXT("航向"), COGText, FLinearColor(1.0f, 0.8f, 0.2f, 1.0f)); // Yellow-orange
	CreateInfoRow(TEXT("►"), TEXT("船首向"), HeadingText, FLinearColor(1.0f, 0.5f, 0.2f, 1.0f)); // Orange

	CreateDivider();

	// ========== Time-Space Section ==========
	CreateSectionTitle(TEXT("时空信息"));
	CreateInfoRow(TEXT("◉"), TEXT("时间"), TimeText, FLinearColor(0.7f, 0.7f, 1.0f, 1.0f)); // Light purple
	CreateInfoRow(TEXT("◉"), TEXT("位置"), PositionText, FLinearColor(0.5f, 0.9f, 1.0f, 1.0f)); // Cyan

	// Add content to background
	BackgroundBorder->AddChild(MainBox);
	ShadowBorder->AddChild(BackgroundBorder);

	// Add shadow border to canvas
	UCanvasPanelSlot* ShadowSlot = RootCanvas->AddChildToCanvas(ShadowBorder);
	ShadowSlot->SetAnchors(FAnchors(1.0f, 0.0f, 1.0f, 0.0f)); // Top-right corner
	ShadowSlot->SetAlignment(FVector2D(1.0f, 0.0f)); // Align to top-right
	ShadowSlot->SetPosition(FVector2D(-20.0f, 20.0f)); // 20 pixels from right and top
	ShadowSlot->SetAutoSize(true);

	return RootCanvas->TakeWidget();
}

void UShipInfoWidget::UpdateShipData()
{
	if (!ShipController || !MMSIText)
		return;

	// Get current ship info
	FString MMSI, Time;
	float SOG, COG, Heading;
	double Latitude, Longitude;

	if (ShipController->GetCurrentShipInfo(MMSI, SOG, COG, Heading, Time, Latitude, Longitude))
	{
		// Update text blocks with better formatting
		MMSIText->SetText(FText::FromString(MMSI.IsEmpty() ? TEXT("N/A") : MMSI));
		SOGText->SetText(FText::FromString(FString::Printf(TEXT("%.1f 节"), SOG)));
		COGText->SetText(FText::FromString(FString::Printf(TEXT("%.1f°"), COG)));
		HeadingText->SetText(FText::FromString(FString::Printf(TEXT("%.1f°"), Heading)));
		TimeText->SetText(FText::FromString(Time));
		PositionText->SetText(FText::FromString(FString::Printf(TEXT("%.6f, %.6f"), Latitude, Longitude)));
	}
}

void UShipInfoWidget::OnCloseButtonClicked()
{
	UE_LOG(LogTemp, Log, TEXT("Close button clicked"));

	// Get the player controller and deselect ship
	if (APlayerController* PC = GetOwningPlayer())
	{
		if (AOceanPlayerController* OceanPC = Cast<AOceanPlayerController>(PC))
		{
			OceanPC->DeselectShip();
		}
	}
}
