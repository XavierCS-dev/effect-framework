# TODO


- Move scene data stuff into its own folder and rename appropriately, and store in current scene handler
- Rebuild mesh loading system to be independent of engine.
  - This include upload mesh functionality, just borrow needed handles
  
- REFACTOR - build function to take needed handles, eg vk::Device etc.
- REFACTOR - CHECK WINDOWING/SCREEN.H
  - potential for renderer class tooo
- Implement overloaded check_error for std::optional and std::expected
- Implement mesh loading from glTF (USD to come later)
- Implement descriptor pattern where useful
- Clean up descripter writer
- Remove copy constructors where appropriate
- Implement move constructors where needed (eg Engine2D, if copy elision isn't present)
- More cleanup, create more builders and structures
- Replace shader code loader with my own vesion
- Review defaults for builders.
- Create deletion queue and free vma memory as well
- clean up swapchain builder
- Remove all vk-guide code, and improve naming
- Remove the static descriptor thingy, replace with the new one, rename

# Notes:
- Mesh is not uploaded to GPU by mesh loader
