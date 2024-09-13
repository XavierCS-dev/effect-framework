# TODO

- Perhaps store needed pipeline structures privatelty and use functions
to update them directly. While keeping some changeable options public.
- More cleanup, create more builders and structures
- Replace shader code loader with my own vesion
- Review defaults for builders.
- Create deletion queue and free vma memory as well
- clean up swapchain builder

# Notes:
- Fix inconsistent use of swapchain and draw image extent..it is all over the place eg
  sometimes swapchain extent is used, sometimes draw image extent is used..find these extents and fix this.
