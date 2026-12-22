#pragma once

#include "../IInteractable.h"

class Lever : public IInteractable
{
public:
    using IInteractable::IInteractable;

    void Interact(InteractionContext &context) override;
    bool CanInteract() const override { return true; }
};
