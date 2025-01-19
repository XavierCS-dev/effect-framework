# TODO

# NEXT STEPS
- Check Engine2D class for notes there
- Update CommandPool to be used in a ring buffer, ie multiple command pool per thread
  - ie, CommandPool itself may need changing to support this, but probably not
- Multithread CommandPool - figure out good approach
- Record submitting arbtitrary data to an abitrary buffer, remember, buffer device address is in use
- Create the C API

- Make mesh system in renderer only for drawing and buffers etc
  
- Implement overloaded check_error for std::optional and std::expected
- Implement descriptor pattern where useful
- Implement move constructors where needed (eg Engine2D, if copy elision isn't present)
- Replace shader code loader with my own vesion
- Review defaults for builders.
- Create deletion queue and free vma memory as well
- clean up swapchain builder
- Remove all vk-guide code, and improve naming
- Remove the static descriptor thingy, replace with the new one, rename

# Notes:
- Mesh is not uploaded to GPU by mesh loader
