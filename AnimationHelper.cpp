#include "pch.h"
#include "AnimationHelper.h"
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Windows.Foundation.Numerics.h>

using namespace winrt;
using namespace Microsoft::UI::Composition;
using namespace Microsoft::UI::Xaml;
using namespace Windows::Foundation::Numerics;

void AnimationHelper::AnimateEntrance(
    UIElement const& element,
    std::chrono::milliseconds delay,
    std::chrono::milliseconds duration)
{
    try
    {
        auto visual = Hosting::ElementCompositionPreview::GetElementVisual(element);
        if (!visual) return;

        auto compositor = visual.Compositor();
        
        Hosting::ElementCompositionPreview::SetIsTranslationEnabled(element, true);

        // Start state
        visual.Opacity(0.0f);
        
        auto propSet = visual.Properties();
        propSet.InsertVector3(L"Translation", { 0.0f, 30.0f, 0.0f });

        // Opacity animation
        auto opacityAnim = compositor.CreateScalarKeyFrameAnimation();
        opacityAnim.InsertKeyFrame(0.0f, 0.0f);
        opacityAnim.InsertKeyFrame(1.0f, 1.0f);
        opacityAnim.Duration(duration);
        opacityAnim.DelayTime(delay);

        // Translation animation
        auto translationAnim = compositor.CreateVector3KeyFrameAnimation();
        translationAnim.InsertKeyFrame(0.0f, { 0.0f, 30.0f, 0.0f });
        
        auto easeOut = compositor.CreateCubicBezierEasingFunction({ 0.1f, 0.9f }, { 0.2f, 1.0f });
        translationAnim.InsertKeyFrame(1.0f, { 0.0f, 0.0f, 0.0f }, easeOut);
        translationAnim.Duration(duration);
        translationAnim.DelayTime(delay);

        visual.StartAnimation(L"Opacity", opacityAnim);
        visual.StartAnimation(L"Translation", translationAnim);
    }
    catch (...) {}
}

void AnimationHelper::AnimateExit(
    UIElement const& element,
    std::chrono::milliseconds duration)
{
    try
    {
        auto visual = Hosting::ElementCompositionPreview::GetElementVisual(element);
        if (!visual) return;

        auto compositor = visual.Compositor();
        Hosting::ElementCompositionPreview::SetIsTranslationEnabled(element, true);

        // Opacity animation
        auto opacityAnim = compositor.CreateScalarKeyFrameAnimation();
        opacityAnim.InsertKeyFrame(1.0f, 0.0f);
        opacityAnim.Duration(duration);

        // Translation animation
        auto translationAnim = compositor.CreateVector3KeyFrameAnimation();
        translationAnim.InsertKeyFrame(1.0f, { 0.0f, 30.0f, 0.0f });
        translationAnim.Duration(duration);

        visual.StartAnimation(L"Opacity", opacityAnim);
        visual.StartAnimation(L"Translation", translationAnim);
    }
    catch (...) {}
}

void AnimationHelper::AnimateScalePop(
    UIElement const& element)
{
    try
    {
        auto visual = Hosting::ElementCompositionPreview::GetElementVisual(element);
        if (!visual) return;

        auto compositor = visual.Compositor();
        
        // Center point for scale
        auto size = visual.Size();
        visual.CenterPoint({ size.x / 2.0f, size.y / 2.0f, 0.0f });

        auto scaleAnim = compositor.CreateVector3KeyFrameAnimation();
        scaleAnim.InsertKeyFrame(0.0f, { 1.0f, 1.0f, 1.0f });
        scaleAnim.InsertKeyFrame(0.5f, { 1.05f, 1.05f, 1.05f });
        scaleAnim.InsertKeyFrame(1.0f, { 1.0f, 1.0f, 1.0f });
        scaleAnim.Duration(std::chrono::milliseconds(200));

        visual.StartAnimation(L"Scale", scaleAnim);
    }
    catch (...) {}
}

void AnimationHelper::EnableImplicitRepositionAnimation(
    UIElement const& element)
{
    try
    {
        auto visual = Hosting::ElementCompositionPreview::GetElementVisual(element);
        if (!visual) return;

        auto compositor = visual.Compositor();
        auto transition = compositor.CreateImplicitAnimationCollection();

        auto repositionAnim = compositor.CreateVector3KeyFrameAnimation();
        repositionAnim.Target(L"Offset");
        repositionAnim.Duration(std::chrono::milliseconds(300));
        
        auto ease = compositor.CreateCubicBezierEasingFunction({ 0.1f, 0.9f }, { 0.2f, 1.0f });
        repositionAnim.InsertExpressionKeyFrame(1.0f, L"this.FinalValue", ease);

        transition.Insert(L"Offset", repositionAnim);
        visual.ImplicitAnimations(transition);
    }
    catch (...) {}
}

void AnimationHelper::AnimateOpacity(
    UIElement const& element,
    float from, float to,
    std::chrono::milliseconds duration)
{
    try
    {
        auto visual = Hosting::ElementCompositionPreview::GetElementVisual(element);
        if (!visual) return;

        auto compositor = visual.Compositor();

        visual.Opacity(from);

        auto opacityAnim = compositor.CreateScalarKeyFrameAnimation();
        opacityAnim.InsertKeyFrame(0.0f, from);
        opacityAnim.InsertKeyFrame(1.0f, to);
        opacityAnim.Duration(duration);

        visual.StartAnimation(L"Opacity", opacityAnim);
    }
    catch (...) {}
}
