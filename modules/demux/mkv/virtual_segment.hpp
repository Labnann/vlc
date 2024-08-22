/*****************************************************************************
 * virtual_segment.hpp : virtual segment implementation in the MKV demuxer
 *****************************************************************************
 * Copyright © 2003-2011 VideoLAN and VLC authors
 *
 * Authors: Laurent Aimar <fenrir@via.ecp.fr>
 *          Steve Lhomme <steve.lhomme@free.fr>
 *          Denis Charmet <typx@dinauz.org>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation; either version 2.1 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin Street, Fifth Floor, Boston MA 02110-1301, USA.
 *****************************************************************************/

#ifndef VLC_MKV_VIRTUAL_SEGMENT_HPP_
#define VLC_MKV_VIRTUAL_SEGMENT_HPP_

#include "mkv.hpp"

#include "matroska_segment.hpp"
#include "chapters.hpp"

#include <vlc_subpicture.h>

namespace mkv {

class mouse_operable {
public:
    virtual unsigned get_x_start() = 0;
    virtual unsigned get_y_start() = 0;
    virtual unsigned get_x_end() = 0;
    virtual unsigned get_y_end() = 0;

    virtual void do_on_mouse_pressed() = 0;
    virtual void do_on_mouse_over() = 0;

    virtual void update() = 0 ;
};


class mouse_event_handler {
    std::vector<mouse_operable*> operables;

    unsigned video_height, video_width;
    bool check_inside(mouse_operable *op, unsigned x, unsigned y) {
            unsigned b_x_start = op->get_x_start();
            unsigned b_y_start = video_height - op->get_y_start();
            unsigned b_x_end = op->get_x_end();
            unsigned b_y_end =  video_height - op->get_y_end();
            printf("-------------E--CLICKED--S:(%d, %d) E:(%d, %d)----\n", 
                   b_x_start, 
                   b_y_start,
                   b_x_end,
                   b_y_end
                   );
           printf ("----------At (%d, %d) ----------\n",x, y);
            if ( x < b_x_start )
                return false;
            if ( x > b_x_end )
                return false;
            if ( y > b_y_start )
                return false;
            if ( y < b_y_end )
                return false;

            return true;
    }

public:

    mouse_event_handler(unsigned h, unsigned w)
    {
        video_height = h;
        video_width = w;
    }

    void addOnMouseOperable(mouse_operable *op) {
        operables.push_back(op);
    }

    bool executeOnMousePressed(unsigned x, unsigned y) {
        bool pressed = false;
        for ( mouse_operable *op : operables) {
            if (check_inside(op, x, y)) {
                op->do_on_mouse_pressed();
                pressed = true;
            }
        }
        return pressed;
    }

    void executeOnMouseOver(unsigned x, unsigned y) {
        for ( mouse_operable *op : operables) {
            if (check_inside(op, x, y))
                op->do_on_mouse_over();
        }
     }


    void update() {
        for ( mouse_operable *op : operables) {
            op->update();
        }
    }
};

class choice_button;

class choice_palette
{
        bool requires_update;
public:
        video_palette_t button_bg_palette;
        video_format_t bg_fmt;
        chapter_codec_vm::choices &choice_map;

        int width;
        int height;
        int selected;

        int btn_count = 0;

        subpicture_t * subpic;


        mouse_event_handler evh;

        choice_palette(subpicture_t *subpicture,
                       unsigned video_height, 
                       unsigned video_width, 
                       chapter_codec_vm::choices &choice,
                       unsigned n_buttons)
        :choice_map(choice),
         evh(video_height, video_width)
        {
            width = video_width/n_buttons;
            height = video_height/10;
            subpic = subpicture;

            button_bg_palette.palette[0][0] = 0x10; // R
            button_bg_palette.palette[0][1] = 0x10; // G
            button_bg_palette.palette[0][2] = 0x10; // B
            button_bg_palette.palette[0][3] = 0x00; // A
            button_bg_palette.i_entries = 1;

            video_format_Init(&bg_fmt, VLC_CODEC_RGBP);
            bg_fmt.i_width          =
            bg_fmt.i_visible_width  = width;
            bg_fmt.i_height         =
            bg_fmt.i_visible_height = height;
            bg_fmt.i_sar_num        = 1;
            bg_fmt.i_sar_den        = 1;
            bg_fmt.p_palette        = &button_bg_palette;
        }

        void add_button (choice_button *btn)
        {
            evh.addOnMouseOperable( (mouse_operable*) btn);
        }

        void update()
        {
            if (!requires_update)
                return;
            requires_update = false;
            evh.update();
        }

        void try_mouse_click(unsigned x, unsigned y)
        {
            requires_update = evh.executeOnMousePressed(x, y);
        }

        void try_mouse_over(unsigned x, unsigned y)
        {
            evh.executeOnMouseOver(x, y);
        }

        void MarkGroupChoiceSelected(const chapter_codec_vm::choice_uid &uid, const chapter_codec_vm::choice_group &group)
        {
            choice_map.SetSelected(uid, group);
        }


        bool IsChoiceSelected(const chapter_codec_vm::choice_uid &uid, const chapter_codec_vm::choice_group &group)
        {
            bool selected = choice_map.GetSelected(group) == uid;
            printf("selected :%d; uid: %s, group: %s\n", selected, uid.c_str(), group->c_str());
            return selected;
        }


};

class choice_button: mouse_operable
{
    subpicture_region_t *button_bg;
    subpicture_region_t *button_spu;
    choice_palette *palette;
    const std::string txt;
    chapter_codec_vm::chapter_choice &choice;
    const chapter_codec_vm::choice_uid &uid;

    unsigned i;

    int state_selected = 0;

    unsigned start_x, start_y, end_x, end_y;

    void update_dims(unsigned button_width, unsigned button_height, unsigned i) 
    {
            start_x = button_width*i;
            start_y = 0;
            end_x = start_x + button_width;
            end_y = button_height;
    }
public:
    unsigned get_x_start() override
    {
            return start_x;
    }

    unsigned get_y_start() override
    {
            return start_y;
    }

    unsigned get_x_end() override
    {
            return end_x;
    }

    unsigned get_y_end() override
    {
            return end_y;
    }


    

    choice_button(choice_palette *palette, 
                  const chapter_codec_vm::choice_uid &uid,
                  chapter_codec_vm::chapter_choice &choice,
                  unsigned i)
    :txt(choice.per_language_text.cbegin()->second),
     choice(choice),
     uid(uid)
    {
            this->palette = palette;
            this->i = i;
            update_dims(palette->width, palette->height, i);
    }

    void update() override
    {
            button_bg = subpicture_region_New(&palette->bg_fmt);
            memset(button_bg->p_picture->p[0].p_pixels, 0, button_bg->p_picture->p[0].i_pitch * button_bg->p_picture->p[0].i_visible_lines);

            button_bg->i_x = start_x;
            button_bg->i_y = start_y;
            button_bg->i_align = SUBPICTURE_ALIGN_BOTTOM | SUBPICTURE_ALIGN_LEFT;
            vlc_spu_regions_push(&palette->subpic->regions, button_bg);

            char show[200];
            sprintf(show, "w: %d, h: %d:: ", palette->width, i);//, i, txt.c_str());



            button_spu = subpicture_region_NewText();
            button_spu->p_text = text_segment_New(txt.c_str());
            button_spu->p_text->style = text_style_Create( STYLE_NO_DEFAULTS );

            int j = 0;
            printf("dbg: update: %d\n", j++);
            button_spu->p_text->style->i_font_color = 0xFFFFFF;
            printf("dbg: update: %d\n", j++);
            button_spu->p_text->style->i_features |= STYLE_HAS_FONT_COLOR;
            if (palette->IsChoiceSelected(uid, choice.group))
            {
                button_spu->p_text->style->i_outline_color = 0xf48b00;
                button_spu->p_text->style->i_outline_width = palette->width/ 30;
                button_spu->p_text->style->i_features |= STYLE_HAS_OUTLINE_COLOR;
            }
            printf("dbg: update: %d\n", j++);
            button_spu->i_max_width = palette->width;
            button_spu->i_max_height = palette->height;
            button_spu->i_x = palette->width* i;
            button_spu->i_y = 0;
            button_spu->i_align = SUBPICTURE_ALIGN_BOTTOM | SUBPICTURE_ALIGN_LEFT;
            printf("dbg: update: %d\n", j++);
            vlc_spu_regions_push(&palette->subpic->regions, button_spu);
    }

    void do_on_mouse_pressed() override
    {
            printf("-------------C--CLICKED----------------\n");
            printf("-------------D--CLICKED----------------\n");
            palette->MarkGroupChoiceSelected(uid, choice.group);
    }

    void do_on_mouse_over() override
    {
            printf("Overing over the button!\n");
            //TODO: Actually change the color
    }
};

/* virtual classes don't own anything but virtual elements so they shouldn't have to delete anything */

class virtual_chapter_c
{
public:
    virtual_chapter_c( matroska_segment_c &seg, chapter_item_c *p_chap, vlc_tick_t start, vlc_tick_t stop, std::vector<virtual_chapter_c *> & sub_chaps ):
        segment(seg), p_chapter(p_chap),
        i_mk_virtual_start_time(start), i_mk_virtual_stop_time(stop),
        sub_vchapters(sub_chaps)
    {}
    ~virtual_chapter_c();

    static virtual_chapter_c * CreateVirtualChapter( chapter_item_c * p_chap,
                                                     matroska_segment_c & main_segment,
                                                     const std::vector<matroska_segment_c*> & opened_segments,
                                                     vlc_tick_t & usertime_offset, bool b_ordered );

    virtual_chapter_c* getSubChapterbyTimecode( vlc_tick_t time );
    bool Leave( );
    bool EnterAndLeave( virtual_chapter_c *p_leaving_vchapter, bool b_enter = true );
    virtual_chapter_c * FindChapter( chapter_uid i_find_uid );
    int PublishChapters( input_title_t & title, int & i_user_chapters, int i_level, bool allow_no_name );

    virtual_chapter_c * BrowseCodecPrivate( chapter_codec_id codec_id,
                                            chapter_cmd_match match );
    bool Enter( bool b_do_subs );
    bool Leave( bool b_do_subs );

    static bool CompareTimecode( const virtual_chapter_c * itemA, const virtual_chapter_c * itemB )
    {
        return ( itemA->i_mk_virtual_start_time < itemB->i_mk_virtual_start_time );
    }

    bool ContainsTimestamp( vlc_tick_t i_pts );

    matroska_segment_c  &segment;
    chapter_item_c      *p_chapter;
    vlc_tick_t          i_mk_virtual_start_time;
    vlc_tick_t          i_mk_virtual_stop_time;
    int                 i_seekpoint_num;
    std::vector<virtual_chapter_c *> sub_vchapters;
#ifdef MKV_DEBUG
    void print();
#endif
};

class virtual_edition_c
{
public:
    virtual_edition_c( chapter_edition_c * p_edition, matroska_segment_c & main_segment, const std::vector<matroska_segment_c*> & opened_segments );
    ~virtual_edition_c();
    std::vector<virtual_chapter_c*> vchapters;

    virtual_chapter_c* getChapterbyTimecode( vlc_tick_t time );
    std::string GetMainName();
    int PublishChapters( input_title_t & title, int & i_user_chapters, int i_level );
    virtual_chapter_c * BrowseCodecPrivate( chapter_codec_id codec_id,
                                            chapter_cmd_match match );

    bool                b_ordered;
    vlc_tick_t          i_duration;
    chapter_edition_c   *p_edition;
    int                 i_seekpoint_num;

private:
    void retimeChapters();
    void retimeSubChapters( virtual_chapter_c * p_vchap );
#ifdef MKV_DEBUG
    void print(){ for( size_t i = 0; i<vchapters.size(); i++ ) vchapters[i]->print(); }
#endif

};

// class holding hard-linked segment together in the playback order
class virtual_segment_c
{
public:
    virtual_segment_c( matroska_segment_c & segment, std::vector<matroska_segment_c*> & opened_segments );
    ~virtual_segment_c();
    std::vector<virtual_edition_c*> veditions;
    std::vector<virtual_edition_c*>::size_type i_current_edition;
    bool                            b_current_vchapter_entered = false;
    int                             i_sys_title = 0;


    inline virtual_edition_c * CurrentEdition()
    {
        if( i_current_edition < veditions.size() )
            return veditions[i_current_edition];
        return NULL;
    }

    virtual_chapter_c * CurrentChapter() const
    {
        return p_current_vchapter;
    }

    matroska_segment_c * CurrentSegment() const
    {
        if ( !p_current_vchapter )
            return NULL;
        return &p_current_vchapter->segment;
    }

    inline vlc_tick_t Duration()
    {
        return veditions[i_current_edition]->i_duration;
    }

    inline std::vector<virtual_edition_c*>* Editions() { return &veditions; }

    virtual_chapter_c *BrowseCodecPrivate( chapter_codec_id codec_id,
                                           chapter_cmd_match match );

    virtual_chapter_c * FindChapter( chapter_uid i_find_uid );

    bool UpdateCurrentToChapter( demux_t & demux );
    bool Seek( demux_t & demuxer, vlc_tick_t i_mk_date, virtual_chapter_c *p_vchapter, bool b_precise = true );

    void AddChoices( const chapter_codec_vm::choices & );
    void HandleMouseClick(unsigned x, unsigned y);
    std::optional<chapter_codec_vm::choice_uid> GetChoice( const chapter_codec_vm::choice_group & ) const;

    chapter_codec_vm::choices       chapter_choices;
private:
    void KeepTrackSelection( const matroska_segment_c & old, const matroska_segment_c & next );

    virtual_chapter_c               *p_current_vchapter = nullptr;

    void UpdateChoices();
    static void UpdateChoice(subpicture_t *p_subpic,
                const video_format_t *prev_src, const video_format_t *p_fmt_src,
                const video_format_t *prev_dst, const video_format_t *p_fmt_dst,
                vlc_tick_t);


    bool                            choices_changed = false;
    std::vector<choice_button*> choice_buttons;
    choice_palette *palette = nullptr;
};

} // namespace

#endif
