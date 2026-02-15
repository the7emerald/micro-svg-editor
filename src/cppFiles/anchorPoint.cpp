#include "anchorPoint.h"

AnchorSign getAnchorSign(AnchorType type)
{
    switch (type)
    {
    case AnchorType::TopLeft:
        return {AnchorScaleValues::Negative, AnchorScaleValues::Negative};
    case AnchorType::Top:
        return {AnchorScaleValues::Zero, AnchorScaleValues::Negative};
    case AnchorType::TopRight:
        return {AnchorScaleValues::Positive, AnchorScaleValues::Negative};
    case AnchorType::Right:
        return {AnchorScaleValues::Positive, AnchorScaleValues::Zero};
    case AnchorType::BottomRight:
        return {AnchorScaleValues::Positive, AnchorScaleValues::Positive};
    case AnchorType::Bottom:
        return {AnchorScaleValues::Zero, AnchorScaleValues::Positive};
    case AnchorType::BottomLeft:
        return {AnchorScaleValues::Negative, AnchorScaleValues::Positive};
    case AnchorType::Left:
        return {AnchorScaleValues::Negative, AnchorScaleValues::Zero};
    default:
        return {AnchorScaleValues::Zero, AnchorScaleValues::Zero};
    }
}