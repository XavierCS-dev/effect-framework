# TODO

# NEXT STEPS
- Change command pool / buffer management to remove the reset buffer flag
  - instead reset whole command pool and reuse buffers as normal
  - Don't submit after each time recording a command buffer, records all the command buffers then submit them together
  - Change submit info to allow the submission of multiple command buffers
  - under submission header, create a class which managed submission of command buffers
    - This will "write" to allocated buffer instead of it writing to itself.
      - the class will just record a command buffer for writing the data to the allocated buffer, and keep any pointers it needs
      - then submit the command buffer just before a draw
    - The status of these command buffers will need to be checked before a draw call is issued
- Record submitting arbtitrary data to an abitrary buffer, remember, buffer device address is in use
- Clean up any compiler errors
- Create the C API for submitting in Rust
- Test results from Rust

- Fix use of `cstdint` where uint32_t is only in global namespace via implementation
  - use `using std::uint32_t`
- Make engine run function one time instead of a loop
  - loop will be handled in Rust

- Make mesh system in renderer only for drawing and buffers etc
  
- REFACTOR - build function to take needed handles, eg vk::Device etc.
- REFACTOR - CHECK WINDOWING/SCREEN.H
  - potential for renderer class tooo
- Implement overloaded check_error for std::optional and std::expected
- Implement descriptor pattern where useful
- Remove copy constructors where appropriate
- Implement move constructors where needed (eg Engine2D, if copy elision isn't present)
- Replace shader code loader with my own vesion
- Review defaults for builders.
- Create deletion queue and free vma memory as well
- clean up swapchain builder
- Remove all vk-guide code, and improve naming
- Remove the static descriptor thingy, replace with the new one, rename

# Notes:
- Mesh is not uploaded to GPU by mesh loader
