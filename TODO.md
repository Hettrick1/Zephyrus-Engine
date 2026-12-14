# TODO

## Priorities

1. Crash when loading a level
2. Crash when deleting components
3. Move the files into a clean folder structure
4. Refactor the editor property drawer
5. TextRenderer is no longer a singleton
6. Transparent meshes

---

## 1. Crash when loading a level

The open level does not wait for the next frame, so the scene is destroyed while its actors and components are still updating.

- [ ] `ISceneContext::LoadSceneFromFileId` only stores a pending file ID.
- [ ] `SceneManager::Update` loads the pending scene at the start of the next frame.
- [ ] Make sure no component or actor is deleted during its own `Update`.
- [ ] `NavGridVolumeComponent` and `NavGridModifierComponent` destructors use `GetRenderer()->GetDebugRenderer()`, which may already be destroyed during a scene teardown. Add null checks.

## 2. Crash when deleting components

- [ ] `Actor` owns its components with `std::vector<std::unique_ptr<Component>>`.
- [ ] `Component::Create` returns `std::unique_ptr<Component>`.
- [ ] Destroy the children before their parent.
- [ ] Delete in a deferred way: mark the object `ActorState::Dead` and delete it at the end of the frame.
- [x] `MaterialInstance` destructor calls `RemoveMaterialListener(this)` on its base material (it is `= default` today, so `Material::mListeners` keeps a dangling pointer).
- [x] `RenderComponent::GetMaterialInstance` returns a copy that is not registered as a listener. Return a reference.
- [x] `Component::RemoveChild` detaches the child from its real parent, even when that parent is not `this`. Start with `if (!child || child->mParent != this) return;`.
- [ ] `AiControllerComponent` keeps `GridNode*` after `ComputeGrid` is run again. Reset `mPath` and `mCurrentNodeTarget` when the grid is rebuilt.

## 3. Move the files
- [ ] Think of a new folder architecture
- [ ] Move the files and fix the include problems

## 4. Transparent meshes

- [ ] Add a transparency flag to the material.
- [ ] Split `mMeshes` into an opaque pass and a transparent pass.
- [ ] Sort the transparent meshes from back to front by camera distance.
- [ ] Draw them with blending enabled and `glDepthMask(GL_FALSE)`.

## 5. TextRenderer is no longer a singleton

- [ ] `RendererOpenGl` owns the `TextRenderer` and exposes it through `IRenderer`.
- [ ] `HudText::Draw` calls `pRenderer.GetTextRenderer()->RenderText(...)`.
- [ ] Add a destructor that deletes `VAO` and `VBO`.
- [ ] `RenderText` takes `const std::string&` instead of `std::string`.
- [ ] The font map is keyed by `char`, so accented characters (UTF-8) are not drawn.

## 6. Editor property drawer

- [ ] One `DrawProperty` wrapper applies the metadata (hidden, disabled, condition, tooltip, category).
- [ ] Split the logic from the ImGui rendering as much as possible.