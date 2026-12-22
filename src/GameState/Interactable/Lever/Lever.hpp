//
// Created by x3r1x on 12/23/26.
//

#pragma once


#include "../IInteractable.h"

class Lever : public IInteractable
{
public:
    using IInteractable::IInteractable;

    void Interact(InteractionContext &context) override;
    bool CanInteract() const override { return true; }
};
