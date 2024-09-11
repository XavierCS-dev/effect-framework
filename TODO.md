# TODO

- Perhaps store needed pipeline structures privatelty and use functions
to update them directly. While keeping some changeable options public.
- More cleanup, create more builders and structures
- Replace shader code loader with my own vesion
- Review defaults for builders.
- Create deletion queue and free vma memory as well
- clean up swapchain builder

# Notes:
- Using MAX_EXTENT constant for draw image size
  - Limit Window size to this value, create options for it to be dynamic..
- Using this MAX_EXTENT as the MAX size causes the colours to shift..fix this
