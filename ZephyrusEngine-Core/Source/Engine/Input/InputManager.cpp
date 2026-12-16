#include "pch.h"
#include "InputManager.h"

namespace Zephyrus::Inputs
{
    InputManager::InputManager(GLFWwindow* pWindow)
        : mWindow(pWindow)
    {
    }

    InputManager::~InputManager()
   {
       mActions.clear();
   }
    
    InputActionBool& InputManager::CreateBool(const std::string& pName)
    {
        mActions[pName] = std::make_unique<InputActionBool>(pName);
        return *static_cast<InputActionBool*>(mActions[pName].get());
    }

    InputActionAxis1D& InputManager::CreateAxis1D(const std::string& pName)
    {
        mActions[pName] = std::make_unique<InputActionAxis1D>(pName);
        return *static_cast<InputActionAxis1D*>(mActions[pName].get());
    }

    InputActionAxis2D& InputManager::CreateAxis2D(const std::string& pName)
    {
        mActions[pName] = std::make_unique<InputActionAxis2D>(pName);
        return *static_cast<InputActionAxis2D*>(mActions[pName].get());
    }

    InputAction* InputManager::GetAction(const std::string& pName)
    {
        auto it = mActions.find(pName);
        return (it != mActions.end()) ? it->second.get() : nullptr;
    }

    void InputManager::NewFrame()
    {
        // reset all axis
        for (auto& [name, action] : mActions)
            {
            if (action->GetType() == ActionType::Axis1D)
            {
                static_cast<InputActionAxis1D*>(action.get())->Reset();
            }

            if (action->GetType() == ActionType::Axis2D)
            {
                static_cast<InputActionAxis2D*>(action.get())->Reset();
            }
        }
    }

    void InputManager::UpdateKeysAndButtons()
    {
        for (auto& [name, actPtr] : mActions)
        {
            auto* act = actPtr.get();
            switch (act->GetType())
            {
                case ActionType::Boolean:
                {
                    auto* b = static_cast<InputActionBool*>(act);
                    bool anyPressed = false;
                    for (int key : b->GetKeys())
                    {
                        if (glfwGetKey(mWindow, key) == GLFW_PRESS)
                        {
                            anyPressed = true;
                            break;
                        }
                    }
                    for (int key : b->GetMouseButtons())
                    {
                        if (glfwGetMouseButton(mWindow, key) == GLFW_PRESS)
                        {
                            anyPressed = true;
                            break;
                        }
                    }

                    if (anyPressed)
                    {
                        if (!b->mIsDown) { b->mIsDown = true; b->TriggerStarted(); }
                        b->TriggerTriggered();
                    }
                    else
                    {
                        if (b->mIsDown) { b->mIsDown = false; b->TriggerReleased(); }
                    }
                }
                break;

                case ActionType::Axis1D:
                {
                    auto* a = static_cast<InputActionAxis1D*>(act);
                    float total = 0.0f;
                    for (auto& [key, val] : a->GetKeyValues())
                    {
                        if (glfwGetKey(mWindow, key) == GLFW_PRESS)
                        {
                            total += val;
                        }
                    }
                    for (auto& [key, val] : a->GetMouseValues())
                    {
                        if (glfwGetMouseButton(mWindow, key) == GLFW_PRESS)
                        {
                            total += val;
                        }
                    }

                    if (total != 0.0f)
                    {
                        if (!a->mIsDown) { a->mIsDown = true; a->TriggerStarted(); }
                        a->TriggerTriggered(total);
                    }
                    else
                    {
                        if (a->mIsDown) { a->mIsDown = false; a->TriggerReleased(); }
                    }
                }
                break;

                case ActionType::Axis2D:
                {
                    auto* a = static_cast<InputActionAxis2D*>(act);
                    Vector2D total { 0.0f, 0.0f };
                    if (a->mIsMouseAxis)
                    {
                        OnMouseMove();
                    }
                        
                    for (auto& [key, value] : a->GetKeyValues())
                    {
                        if (glfwGetKey(mWindow, key) == GLFW_PRESS)
                        {
                            total += value;
                        }
                    }
                        
                    for (auto& [key, val] : a->GetMouseValues())
                    {
                        if (glfwGetMouseButton(mWindow, key) == GLFW_PRESS)
                        {
                            total += val;
                        }
                    }

                    if (total.x != 0.0f || total.y != 0.0f)
                    {
                        if (!a->mIsDown) { a->mIsDown = true; a->TriggerStarted(); }
                        a->TriggerTriggered(total);
                    }
                    else
                    {
                        if (a->mIsDown) { a->mIsDown = false; a->TriggerReleased(); }
                    }
                }
                break;
            }
        }
    }

    void InputManager::UpdateGamepad()
    {
        // TODO: Implement
    }

    void InputManager::OnMouseMove()
    {
        double xpos, ypos;

        glfwGetCursorPos(mWindow, &xpos, &ypos);
        
        Vector2D delta = { (float)xpos - mMousePos.x, (float)ypos - mMousePos.y };
        
        // Update mouse pos
        mMousePos += delta;

        if (mIsMouseRelative)
        {
            int w, h;
            glfwGetWindowSize(mWindow, &w, &h);
            double centerX = w / 2.0;
            double centerY = h / 2.0;
            glfwSetCursorPos(mWindow, centerX, centerY);
            mMousePos = { (float)centerX, (float)centerY };
        }

       // Send delta to all mouse axes
       for (auto& [name, act] : mActions)
       {
           if (act->GetType() == ActionType::Axis2D && act->mIsMouseAxis)
           {
               auto* axis = static_cast<InputActionAxis2D*>(act.get());
            
               if (!mMouseWasActive && (delta.x != 0 || delta.y != 0))
               {
                   mMouseWasActive = true;
                   axis->TriggerStarted();
               }

               if (delta.x != 0 || delta.y != 0)
                   axis->TriggerTriggered(delta);
               else if (mMouseWasActive)
               {
                   mMouseWasActive = false;
                   axis->TriggerReleased();
               }
           }
       }
    }

    void InputManager::OnScroll(double pXOffset, double pYOffset)
    {
        // TODO: Emit a scroll action if needed
    }

    void InputManager::SetPriority()
    {
       glfwSetWindowUserPointer(mWindow, this);
    }
}
