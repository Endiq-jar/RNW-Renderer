#ifdef __cplusplus
extern "C"
{
#endif
#ifndef _GL4ES_GLSTATE_H_
#define _GL4ES_GLSTATE_H_

#include "oldprogram.h"
#include "fog.h"
#include "fpe.h"
#include "light.h"
#include "pointsprite.h"
#include "queries.h"
#include "texture.h"
#include "state.h"
#include "stack.h"
#include "stencil.h"
#include "init.h"

    struct glstate_s {
        int dummy[16]; // dummy zone, test for memory overwriting...
        displaylist_state_t list;
        enable_state_t enable;
        map_grid_t map_grid[2];
        map_states_t map1, map2;
        khash_t(gllisthead) * headlists; // shared
        texgen_state_t texgen[MAX_TEX * TEXTURE_IMAGE_MAGNIFICATION];
        texenv_state_t texenv[MAX_TEX * TEXTURE_IMAGE_MAGNIFICATION];
        texture_state_t texture;
        GLboolean colormask[4];
        int render_mode;
        int polygon_mode;
        int clamp_read_color;
        namestack_t namestack;
        GLfloat mvp_matrix[16];
        int mvp_matrix_dirty;
        GLfloat inv_mv_matrix[16];
        int inv_mv_matrix_dirty;
        GLfloat normal_matrix[9];
        int normal_matrix_dirty;
        matrixstack_t* modelview_matrix;
        matrixstack_t* projection_matrix;
        matrixstack_t** texture_matrix;
        matrixstack_t** arb_matrix;
        int matrix_mode;
        selectbuf_t selectbuf;
        khash_t(glvao) * vaos;
        khash_t(buff) * buffers; // shared
        glvao_t* vao;
        glbuffer_t* defaultvbo;
        glvao_t* defaultvao;
        GLfloat vavalue[MAX_VATTRIB][4]; // the "static" value of a VA
        GLfloat* vertex;                 // shortcut to actual vavalue...
        GLfloat* color;
        GLfloat* secondary;
        GLfloat* texcoord[MAX_TEX * TEXTURE_IMAGE_MAGNIFICATION];
        GLfloat* normal;
        GLfloat* fogcoord; // last shortcut
        int type_error;
        GLenum shim_error;
        GLint vp[4];
        glstack_t* stack;
        glclientstack_t* clientStack;
        raster_state_t raster;
        GLuint* actual_tex2d;  // store the texture actually bounded TEX2D unit, because it's shared... (TODO: all
                               // binding and not only TEX2D)
        int bound_changed;     // 0 if not changed or max TMU if changed...
        int fpe_bound_changed; // same but for fpe
#ifdef TEXSTREAM
        int bound_stream[MAX_TEX * TEXTURE_IMAGE_MAGNIFICATION]; // should be shared too
#endif
        int emulatedPixmap;
        int emulatedWin;
        int* shared_cnt;
        light_state_t light;
        fog_t fog;
        material_state_t material;
        stencil_t stencil;
        float planes[MAX_CLIP_PLANES][4];
        pointsprite_t pointsprite;
        linestipple_t linestipple;
        GLenum shademodel;
        GLenum alphafunc;
        GLfloat alpharef;
        GLenum logicop;
        glsl_t* glsl; // shared
        fpe_state_t* fpe_state;
        fpe_fpe_t* fpe;
        fpestatus_t fpe_client;
        fpe_cache_t* fpe_cache;
        gleshard_t* gleshard; // shared
        glesblit_t* blit;
        fbo_t fbo;
        int fbowidth, fboheight; // initial size (useful only on LIBGL_FB=1 or 2)
        depth_state_t depth;
        face_state_t face;
        GLint instanceID;
        GLint proxy_width;
        GLint proxy_height;
        GLint proxy_intformat;
        // scratch array
        int scratch_alloc;
        void* scratch;
        // Sky Wrapper: reusable storage for allocation-free draw batching.
        // sw_scratch_indices is a grow-only per-call conversion buffer for
        // index data whose lifetime is bounded by the draw call itself
        // (converted / widened indices handed either straight to the driver
        // or to a renderlist that is drawn and released in the same call).
        // sw_quads_indices caches the quads->triangles index table (moved
        // here from function-statics, which were shared across contexts).
        // sw_list_pool recycles renderlist_t structs churned by the batcher
        // every frame. Everything is freed with the context.
        GLushort* sw_scratch_indices;
        int sw_scratch_indices_alloc;
        // Sky Wrapper: reusable staging buffer for texture upload
        // pixel-unpack fixups (UNPACK_ROW_LENGTH / skip handling). Grow-only,
        // call-scoped users, freed with the context.
        GLubyte* sw_tex_stage;
        int sw_tex_stage_alloc;
        GLushort* sw_quads_indices;
        int sw_quads_indices_alloc;
        int sw_quads_indices_first;
        int sw_list_pool_n;
        renderlist_t* sw_list_pool[32];
        // glBegin/glEnd merger
        int merger_cap;
        GLfloat* merger_master;
        GLfloat* merger_secondary;
        GLfloat* merger_tex[(MAX_TEX - 2) * TEXTURE_IMAGE_MAGNIFICATION];
        int merger_indice_cap;
        GLushort* merger_indices;
        int merger_used;
        // scratch VBO
        GLuint scratch_vertex;
        GLsizei scratch_vertex_size;
        GLuint scratch_indices;
        GLsizei scratch_indices_size;
        // Implementation read
        GLenum readf; // implementation Read Format
        GLenum readt; // implementation Read Type
        // Get extension
        GLubyte* extensions;
        int num_extensions;
        GLubyte** extensions_list;
        // Texture adjust helper
        void* helper_tex[MAX_TEX * TEXTURE_IMAGE_MAGNIFICATION];
        int helper_texlen[MAX_TEX * TEXTURE_IMAGE_MAGNIFICATION];
        GLfloat* texgened[MAX_TEX * TEXTURE_IMAGE_MAGNIFICATION];
        int texgenedsz[MAX_TEX * TEXTURE_IMAGE_MAGNIFICATION];
        // Sampler
        samplers_t samplers;
        // Queries
        queries_t queries;
        // Binded buffer (if used)
        bind_buffers_t bind_buffer;
        // Blend status
        float blend_color[4];
        GLenum blendsfactorrgb;
        GLenum blenddfactorrgb;
        GLenum blendsfactoralpha;
        GLenum blenddfactoralpha;
        GLenum blendeqrgb;
        GLenum blendeqalpha;
    }; // glstate_t defined in oldprogram.h

#endif // _GL4ES_GLSTATE_H_
#ifdef __cplusplus
}
#endif