# TODO

# NEXT STEPS
- Update CommandPool to be used in a ring buffer, ie multiple command pool per thread
  - ie, CommandPool itself may need changing to support this, but probably not
- Multithread CommandPool
  - How this would work for drawing:
    - Draw call has its own command pool and runs on main thread.
    - Other data submissions have their own command pool and uses a separate thread.
    - When drawing, wait host side for previous draw to complete. Then submit draw call
    where wait semaphore is the one for the data submission command pool.
- Record submitting arbtitrary data to an abitrary buffer, remember, buffer device address is in use
- Clean up any compiler errors
- Create the C API for submitting in Rust
- Test results from Rust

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
