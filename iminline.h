#ifndef IMAGER_IMINLINE_H
#define IMAGER_IMINLINE_H

static inline int
im_mult_overflow2(size_t *out, size_t sz1, size_t sz2) {
  *out = im_size_t_max;
  if (sz1 == 0 || sz2 == 0)
    return 1;
  size_t work_sz = sz1 * sz2;
  if (work_sz / sz1 != sz2)
    return 1;
  *out = work_sz;
  return 0;
}

static inline int
im_mult_overflow3(size_t *out, size_t sz1, size_t sz2, size_t sz3) {
  *out = im_size_t_max;
  if (sz1 == 0 || sz2 == 0 || sz3 == 0)
    return 1;
  size_t work_sz = sz1 * sz2 * sz3;
  if (work_sz / sz1 / sz2 != sz3)
    return 1;
  *out = work_sz;
  return 0;
}

static inline int
im_mult_overflow4(size_t *out, size_t sz1, size_t sz2, size_t sz3,
                   size_t sz4) {
  *out = im_size_t_max;
  if (sz1 == 0 || sz2 == 0 || sz3 == 0 || sz4 == 0)
    return 1;
  size_t work_sz = sz1 * sz2 * sz3 * sz4;
  if (work_sz / sz1 / sz2 / sz3 != sz4)
    return 1;
  *out = work_sz;
  return 0;
}

static inline io_glue *
im_io_new_cb(im_context_t ctx, void *p, i_io_readl_t readcb, i_io_writel_t writecb,
              i_io_seekl_t seekcb, i_io_closel_t closecb,
              i_io_destroyl_t destroycb) {
  return im_io_new_cb8(ctx, p, readcb, writecb, seekcb, closecb,
                       destroycb, NULL);
}

static inline io_type
i_io_type(io_glue *ig) {
  return ig->type;
}

static inline ssize_t
i_io_raw_read(io_glue *ig, void *buf, size_t size) {
  return ig->vtbl->readcb(ig, buf, size);
}

static inline ssize_t
i_io_raw_write(io_glue *ig, const void *data, size_t size) {
  return ig->vtbl->writecb(ig, data, size);
}

static inline off_t
i_io_raw_seek(io_glue *ig, off_t offset, int whence) {
  return ig->vtbl->seekcb(ig, offset, whence);
}

static inline int
i_io_raw_close(io_glue *ig) {
  return ig->vtbl->closecb(ig);
}

static inline int
i_io_is_buffered(io_glue *ig) {
  return ig->buffered;
}

static inline off_t
i_io_size(io_glue *ig) {
  return ig->vtbl->sizecb ? ig->vtbl->sizecb(ig) : (off_t)-1;
}

static inline int
i_io_mmap(io_glue *ig, const void **pdata, size_t *psize) {
  return ig->vtbl->mmapcb ? ig->vtbl->mmapcb(ig, pdata, psize) : 0;
}

static inline int
i_io_munmap(io_glue *ig) {
  return ig->vtbl->munmapcb ? ig->vtbl->munmapcb(ig) : 0;
}

/*
=item im_img_8_file_new(ctx, x, y, ch)
X<im_img_8_file_new API>X<i_img_8_file_new API>
=category File Image creation/destruction
=synopsis i_img *img = im_img_8_file_new(aIMCTX, width, height, channels);
=synopsis i_img *img = i_img_8_file_new(width, height, channels);

Creates a new 8-bit per sample image object I<x> pixels wide, and I<y>
pixels high with I<ch> channels if and only if that image is within
the image file limits.

Returns NULL on failure, due to exceeding the image file limits or
running out of memory allocating the image surface.

=cut
*/

static inline i_img *
im_img_8_file_new(pIMCTX, i_img_dim x, i_img_dim y, int ch) {
  if (!im_int_check_image_file_limits(my_im_ctx, x, y, ch, 1))
    return NULL;
  return im_img_8_new(my_im_ctx, x, y, ch);
}

/*
=item im_img_16_file_new(ctx, x, y, ch)
X<im_img_16_file_new API>X<i_img_16_file_new API>
=category File Image creation/destruction
=synopsis i_img *img = im_img_16_file_new(aIMCTX, width, height, channels);
=synopsis i_img *img = i_img_16_file_new(width, height, channels);

Creates a new 16-bit per sample image object I<x> pixels wide, and
I<y> pixels high with I<ch> channels if and only if that image is
within the image file limits.

Returns NULL on failure, due to exceeding the image file limits or
running out of memory allocating the image surface.

=cut
*/

static inline i_img *
im_img_16_file_new(pIMCTX, i_img_dim x, i_img_dim y, int ch) {
  if (!im_int_check_image_file_limits(my_im_ctx, x, y, ch, 2))
    return NULL;
  return im_img_16_new(my_im_ctx, x, y, ch);
}

/*
=item im_img_double_file_new(ctx, x, y, ch)
X<im_img_double_file_new API>X<i_img_16_file_new API>
=category File Image creation/destruction
=synopsis i_img *img = im_img_double_file_new(aIMCTX, width, height, channels);
=synopsis i_img *img = i_img_double_file_new(width, height, channels);

Creates a new double per sample image object I<x> pixels wide, and
I<y> pixels high with I<ch> channels if and only if that image is
within the image file limits.

Returns NULL on failure, due to exceeding the image file limits or
running out of memory allocating the image surface.

=cut
*/

static inline i_img *
im_img_double_file_new(pIMCTX, i_img_dim x, i_img_dim y, int ch) {
  if (!im_int_check_image_file_limits(my_im_ctx, x, y, ch, sizeof(double)))
    return NULL;
  return im_img_double_new(my_im_ctx, x, y, ch);
}

/*
=item im_img_pal_file_new(ctx, x, y, ch)
X<im_img_pal_file_new API>X<i_img_pal_file_new API>
=category File Image creation/destruction
=synopsis i_img *img = im_img_pal_file_new(aIMCTX, width, height, channels);
=synopsis i_img *img = i_img_pal_file_new(width, height, channels);

Creates a new paletted image object I<x> pixels wide, and I<y> pixels
high with I<ch> channels if and only if that image is within the image
file limits.

Returns NULL on failure, due to exceeding the image file limits or
running out of memory allocating the image surface.

=cut
*/

static inline i_img *
im_img_pal_file_new(pIMCTX, i_img_dim x, i_img_dim y, int ch) {
  if (!im_int_check_image_file_limits(my_im_ctx, x, y, ch, 1))
    return NULL;
  return im_img_pal_new(my_im_ctx, x, y, ch, 256);
}

#endif
