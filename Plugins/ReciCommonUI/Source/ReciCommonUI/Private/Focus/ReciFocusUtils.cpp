// Copyright (c) 2026 shjh3117. Licensed under the MIT License; see LICENSE.

#include "Focus/ReciFocusUtils.h"

#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetTree.h"
#include "CommonActivatableWidget.h"
#include "CommonButtonBase.h"
#include "Components/Widget.h"
#include "Input/CommonUIActionRouterBase.h"
#include "Slate/SObjectWidget.h"
#include "Widgets/SWidget.h"

namespace UE::ReciCommonUI::Private
{
	bool HoldsKeepableFocus(const UCommonActivatableWidget& Screen, const TSharedPtr<SWidget>& Focused)
	{
		const TSharedPtr<SWidget> ScreenWidget = Screen.GetCachedWidget();
		if (!Focused || !ScreenWidget || Focused == ScreenWidget)
		{
			return false;
		}
		// The activatable tree CommonUI builds from Slate parents: focus inside a nested activatable widget is that
		// widget's, whether it is open or closing.
		if (UCommonUIActionRouterBase::FindActivatable(Focused, nullptr) != &Screen)
		{
			return false;
		}
		// A hidden, collapsed or disabled widget on the way up cannot hold focus that the player sees and acts on.
		for (TSharedPtr<SWidget> Widget = Focused; Widget; Widget = Widget->GetParentWidget())
		{
			if (!Widget->GetVisibility().IsVisible() || !Widget->IsEnabled())
			{
				return false;
			}
			if (Widget == ScreenWidget)
			{
				return true;
			}
		}
		return false;
	}

	UWidget* FindFocusedWidget(const UCommonActivatableWidget& Screen, const TSharedPtr<SWidget>& Focused)
	{
		const TSharedPtr<SWidget> ScreenWidget = Screen.GetCachedWidget();
		if (!Focused || !ScreenWidget)
		{
			return nullptr;
		}
		const FName ObjectWidgetType = SObjectWidget::StaticWidgetClass().GetWidgetType();
		for (TSharedPtr<SWidget> Walker = Focused; Walker; Walker = Walker->GetParentWidget())
		{
			if (Walker->GetType() == ObjectWidgetType)
			{
				if (UUserWidget* OwnerUserWidget = StaticCastSharedPtr<SObjectWidget>(Walker)->GetWidgetObject())
				{
					if (Walker == Focused)
					{
						return OwnerUserWidget;
					}
					if (OwnerUserWidget->WidgetTree)
					{
						if (UWidget* Found = OwnerUserWidget->WidgetTree->FindWidget(Focused.ToSharedRef()))
						{
							return Found;
						}
						UWidget* ExactMatch = nullptr;
						OwnerUserWidget->WidgetTree->ForEachWidget([&ExactMatch, &Focused](UWidget* Widget)
						{
							if (!ExactMatch && Widget && Widget->GetCachedWidget() == Focused)
							{
								ExactMatch = Widget;
							}
						});
						if (ExactMatch)
						{
							return ExactMatch;
						}
						// CommonButtonBase wraps its focusable SCommonButton directly inside UCommonButtonInternalBase's
						// SBox (its cached widget), so no UWidget's cached widget is SCommonButton itself. Returning the
						// CommonButtonBase keeps focus on it through CommonUI's standard DesiredTarget path.
						if (UCommonButtonBase* CommonButton = Cast<UCommonButtonBase>(OwnerUserWidget);
							CommonButton && CommonButton->GetIsFocusable())
						{
							if (const TSharedPtr<SWidget> FocusedParent = Focused->GetParentWidget();
								FocusedParent && Cast<UCommonButtonInternalBase>(OwnerUserWidget->WidgetTree->FindWidget(FocusedParent.ToSharedRef())))
							{
								return CommonButton;
							}
						}
					}
				}
			}
			if (Walker == ScreenWidget)
			{
				break;
			}
		}
		return nullptr;
	}
}
