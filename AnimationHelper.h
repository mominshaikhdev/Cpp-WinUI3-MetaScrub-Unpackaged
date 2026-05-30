#pragma once
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <chrono>

class AnimationHelper
{
public:
    // Fade + slide-up entrance for any UIElement
    static void AnimateEntrance(
        winrt::Microsoft::UI::Xaml::UIElement const& element,
        std::chrono::milliseconds delay = std::chrono::milliseconds(0),
        std::chrono::milliseconds duration = std::chrono::milliseconds(400));

    // Fade out + slide down exit
    static void AnimateExit(
        winrt::Microsoft::UI::Xaml::UIElement const& element,
        std::chrono::milliseconds duration = std::chrono::milliseconds(250));

    // Scale pop (1.0 -> 1.05 -> 1.0) for button press feedback
    static void AnimateScalePop(
        winrt::Microsoft::UI::Xaml::UIElement const& element);

    // Spring-based implicit reposition animation for list items
    static void EnableImplicitRepositionAnimation(
        winrt::Microsoft::UI::Xaml::UIElement const& element);

    // Smooth opacity fade
    static void AnimateOpacity(
        winrt::Microsoft::UI::Xaml::UIElement const& element,
        float from, float to,
        std::chrono::milliseconds duration = std::chrono::milliseconds(300));
};
