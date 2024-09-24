# TODO

- Cleanup growable allocator, the allocated buffer etc, switch to builder method where possible
- Remove copy constructors
- Implement move constructors where needed (eg Engine2D, if copy elision isn't present)
- Perhaps store needed pipeline structures privatelty and use functions
to update them directly. While keeping some changeable options public.
- More cleanup, create more builders and structures
- Replace shader code loader with my own vesion
- Review defaults for builders.
- Create deletion queue and free vma memory as well
- clean up swapchain builder
- Remove all vk-guide code, and improve naming
- Remove the static descriptor thingy, replace with the new one, rename

# Notes:
