#pragma once

namespace EUI::AnimationPresets
{
enum class Phase
{
    In,
    Out,
    Attention
};

enum class Motion
{
    Fade,
    Flip,
    Roll,
    Spin,
    Tada,
    Zoom,
    Flash,
    Jello,
    Pulse,
    Scale,
    Shake,
    Slide,
    Swing,
    Bounce,
    Rotate,
    Wobble,
    HeadShake,
    HeartBeat,
    LightSpeed,
    RubberBand
};

struct Effect
{
    const char *name;
    Motion motion;
    Phase phase;
    int x = 0;
    int y = 0;
};

const Effect effects[] = {{"fadeIn", Motion::Fade, Phase::In},
                          {"fadeOut", Motion::Fade, Phase::Out},
                          {"slideInUp", Motion::Slide, Phase::In, 0, 1},
                          {"slideInLeft", Motion::Slide, Phase::In, -1},
                          {"scaleIn", Motion::Scale, Phase::In},
                          {"scaleOut", Motion::Scale, Phase::Out},
                          {"shake", Motion::Shake, Phase::Attention, 1},
                          {"pulse", Motion::Pulse, Phase::Attention},
                          {"fadeInUp", Motion::Fade, Phase::In, 0, 1},
                          {"fadeInDown", Motion::Fade, Phase::In, 0, -1},
                          {"fadeInLeft", Motion::Fade, Phase::In, -1},
                          {"fadeInRight", Motion::Fade, Phase::In, 1},
                          {"fadeOutUp", Motion::Fade, Phase::Out, 0, -1},
                          {"fadeOutDown", Motion::Fade, Phase::Out, 0, 1},
                          {"fadeOutLeft", Motion::Fade, Phase::Out, -1},
                          {"fadeOutRight", Motion::Fade, Phase::Out, 1},
                          {"fadeInTopLeft", Motion::Fade, Phase::In, -1, -1},
                          {"fadeInTopRight", Motion::Fade, Phase::In, 1, -1},
                          {"fadeInBottomLeft", Motion::Fade, Phase::In, -1, 1},
                          {"fadeInBottomRight", Motion::Fade, Phase::In, 1, 1},
                          {"fadeOutTopLeft", Motion::Fade, Phase::Out, -1, -1},
                          {"fadeOutTopRight", Motion::Fade, Phase::Out, 1, -1},
                          {"fadeOutBottomLeft", Motion::Fade, Phase::Out, -1, 1},
                          {"fadeOutBottomRight", Motion::Fade, Phase::Out, 1, 1},
                          {"slideInDown", Motion::Slide, Phase::In, 0, -1},
                          {"slideInRight", Motion::Slide, Phase::In, 1},
                          {"slideOutUp", Motion::Slide, Phase::Out, 0, -1},
                          {"slideOutDown", Motion::Slide, Phase::Out, 0, 1},
                          {"slideOutLeft", Motion::Slide, Phase::Out, -1},
                          {"slideOutRight", Motion::Slide, Phase::Out, 1},
                          {"zoomIn", Motion::Zoom, Phase::In},
                          {"zoomOut", Motion::Zoom, Phase::Out},
                          {"zoomInUp", Motion::Zoom, Phase::In, 0, 1},
                          {"zoomInDown", Motion::Zoom, Phase::In, 0, -1},
                          {"zoomInLeft", Motion::Zoom, Phase::In, -1},
                          {"zoomInRight", Motion::Zoom, Phase::In, 1},
                          {"zoomOutUp", Motion::Zoom, Phase::Out, 0, -1},
                          {"zoomOutDown", Motion::Zoom, Phase::Out, 0, 1},
                          {"zoomOutLeft", Motion::Zoom, Phase::Out, -1},
                          {"zoomOutRight", Motion::Zoom, Phase::Out, 1},
                          {"rotateIn", Motion::Rotate, Phase::In},
                          {"rotateOut", Motion::Rotate, Phase::Out},
                          {"rotateInUpLeft", Motion::Rotate, Phase::In, -1, -1},
                          {"rotateInUpRight", Motion::Rotate, Phase::In, 1, -1},
                          {"rotateInDownLeft", Motion::Rotate, Phase::In, -1, 1},
                          {"rotateInDownRight", Motion::Rotate, Phase::In, 1, 1},
                          {"rotateOutUpLeft", Motion::Rotate, Phase::Out, -1, -1},
                          {"rotateOutUpRight", Motion::Rotate, Phase::Out, 1, -1},
                          {"rotateOutDownLeft", Motion::Rotate, Phase::Out, -1, 1},
                          {"rotateOutDownRight", Motion::Rotate, Phase::Out, 1, 1},
                          {"bounce", Motion::Bounce, Phase::Attention},
                          {"bounceIn", Motion::Bounce, Phase::In},
                          {"bounceOut", Motion::Bounce, Phase::Out},
                          {"bounceInUp", Motion::Bounce, Phase::In, 0, 1},
                          {"bounceInDown", Motion::Bounce, Phase::In, 0, -1},
                          {"bounceInLeft", Motion::Bounce, Phase::In, -1},
                          {"bounceInRight", Motion::Bounce, Phase::In, 1},
                          {"bounceOutUp", Motion::Bounce, Phase::Out, 0, -1},
                          {"bounceOutDown", Motion::Bounce, Phase::Out, 0, 1},
                          {"bounceOutLeft", Motion::Bounce, Phase::Out, -1},
                          {"bounceOutRight", Motion::Bounce, Phase::Out, 1},
                          {"flip", Motion::Flip, Phase::Attention, 0, 1},
                          {"flipInX", Motion::Flip, Phase::In, 1},
                          {"flipInY", Motion::Flip, Phase::In, 0, 1},
                          {"flipOutX", Motion::Flip, Phase::Out, 1},
                          {"flipOutY", Motion::Flip, Phase::Out, 0, 1},
                          {"shakeX", Motion::Shake, Phase::Attention, 1},
                          {"shakeY", Motion::Shake, Phase::Attention, 0, 1},
                          {"swing", Motion::Swing, Phase::Attention},
                          {"tada", Motion::Tada, Phase::Attention},
                          {"wobble", Motion::Wobble, Phase::Attention},
                          {"jello", Motion::Jello, Phase::Attention},
                          {"rubberBand", Motion::RubberBand, Phase::Attention},
                          {"flash", Motion::Flash, Phase::Attention},
                          {"heartBeat", Motion::HeartBeat, Phase::Attention},
                          {"headShake", Motion::HeadShake, Phase::Attention},
                          {"spin", Motion::Spin, Phase::Attention},
                          {"rollIn", Motion::Roll, Phase::In, -1},
                          {"rollOut", Motion::Roll, Phase::Out, 1},
                          {"lightSpeedInLeft", Motion::LightSpeed, Phase::In, -1},
                          {"lightSpeedInRight", Motion::LightSpeed, Phase::In, 1},
                          {"lightSpeedOutLeft", Motion::LightSpeed, Phase::Out, -1},
                          {"lightSpeedOutRight", Motion::LightSpeed, Phase::Out, 1}};

}
