// Copyright (C) 2003-2024 VLC authors and VideoLAN
// SPDX-License-Identifier: LGPL-2.1-or-later
//
// chapter_command_script.cpp : DVD codec for Matroska Chapter Codecs
// Authors: Laurent Aimar <fenrir@via.ecp.fr>
//          Steve Lhomme <steve.lhomme@free.fr>


#include "chapter_command_script.hpp"
#include "virtual_segment.hpp"

namespace mkv {

bool matroska_script_codec_common_c::Enter()
{
    bool f_result = false;
    ChapterProcess::iterator index = enter_cmds.begin();
    while ( index != enter_cmds.end() )
    {
        if ( (*index).GetSize() )
        {
            vlc_debug( l, "Matroska Script enter command" );
            f_result |= get_interpreter().Interpret( (*index).GetBuffer(), (*index).GetSize() );
        }
        ++index;
    }
    return f_result;
}

bool matroska_script_codec_common_c::Leave()
{
    bool f_result = false;
    ChapterProcess::iterator index = leave_cmds.begin();
    while ( index != leave_cmds.end() )
    {
        if ( (*index).GetSize() )
        {
            vlc_debug( l, "Matroska Script leave command" );
            f_result |= get_interpreter().Interpret( (*index).GetBuffer(), (*index).GetSize() );
        }
        ++index;
    }
    return f_result;
}

//Matroska Script
const std::string matroska_script_interpretor_c::CMD_MS_GOTO_AND_PLAY = "GotoAndPlay";

// see http://www.matroska.org/technical/specs/chapters/index.html#mscript
//  for a description of existing commands
bool matroska_script_interpretor_c::Interpret( const binary * p_command, size_t i_size )
{
    bool b_result = false;

    std::string sz_command( reinterpret_cast<const char*> (p_command), i_size );

    vlc_debug( l, "command : %s", sz_command.c_str() );

    if ( sz_command.compare( 0, CMD_MS_GOTO_AND_PLAY.size(), CMD_MS_GOTO_AND_PLAY ) == 0 )
    {
        size_t i,j;

        // find the (
        for ( i=CMD_MS_GOTO_AND_PLAY.size(); i<sz_command.size(); i++)
        {
            if ( sz_command[i] == '(' )
            {
                i++;
                break;
            }
        }
        // find the )
        for ( j=i; j<sz_command.size(); j++)
        {
            if ( sz_command[j] == ')' )
            {
                i--;
                break;
            }
        }

        std::string st = sz_command.substr( i+1, j-i-1 );
        chapter_uid i_chapter_uid = std::stoul( st );

        virtual_segment_c *p_vsegment;
        virtual_chapter_c *p_vchapter = vm.FindVChapter( i_chapter_uid, p_vsegment );

        if ( p_vchapter == NULL )
            vlc_debug( l, "Chapter %" PRId64 " not found", i_chapter_uid);
        else
        {
            if ( !p_vchapter->EnterAndLeave( vm.GetCurrentVSegment()->CurrentChapter(), false ) )
                vm.JumpTo( *p_vsegment, *p_vchapter );
            b_result = true;
        }
    }

    return b_result;
}




//MatroskaJS
const std::string matroska_js_interpreter_c::CMD_MS_GOTO_AND_PLAY = "GotoAndPlay";
const std::string matroska_js_interpreter_c::CMD_MS_LOG_MSG = "LogMsg";

static matroska_js_interpreter_c* receive_interpreter_object(duk_context *ctx)
{
    duk_push_global_object(ctx);
    duk_get_prop_string(ctx, -1,  DUK_HIDDEN_SYMBOL("interpreter_obj"));
    matroska_js_interpreter_c *interpretor = static_cast<matroska_js_interpreter_c*>( duk_get_pointer(ctx, -1));

    return interpretor;
}

bool matroska_js_interpreter_c:: gotoChapter(int64_t i_chapter_uid)
{
    virtual_segment_c *p_vsegment;
    virtual_chapter_c *p_vchapter = vm.FindVChapter( i_chapter_uid, p_vsegment );

    if ( p_vchapter == NULL )
        vlc_debug( l, "Chapter %" PRId64 " not found", i_chapter_uid);
    else
    {
        if ( !p_vchapter->EnterAndLeave( vm.GetCurrentVSegment()->CurrentChapter(), false ) )
        {
            vm.JumpTo( *p_vsegment, *p_vchapter );
        }
        return true;
    }

    return false;
}


/**
 * execute_GotoAndPlay:
 * Handles Matroska Script GotoAndPlay command by jumping to the
 * designated chapter.
 *
 * Takes an arguement string containing,
 * GotoAndPlay Command Parameter:
 *
 * chapter_uid      string: The goto chapter uid.
 *
 */
bool matroska_js_interpreter_c::execute_GotoAndPlay(const std::string &arg)
{
    int64_t i_chapter_uid = atoll( arg.c_str() );
    bool b_result = gotoChapter(i_chapter_uid);

    return b_result;
}

duk_ret_t matroska_js_interpreter_c::js_execute_GotoAndPlay(duk_context *ctx)
{
//    int n = duk_get_top(ctx); //read total number of args

    const char* arg = duk_to_string(ctx, 0);

    auto interpretor = receive_interpreter_object(ctx);
    interpretor->execute_GotoAndPlay(arg);

    return 0;

}

/**
 * execute_LogMsg:
 * Handles Matroska Script LogMsg command by logging the passed
 * parameter.
 *
 * Takes an arguement string containing,
 * LogMsg Command Parameter:
 *
 * arg      string: The string to be logged.
 *
 */
bool matroska_js_interpreter_c::execute_LogMsg(const std::string &arg)
{
    vlc_info(l, "%s\n", arg.c_str());
    return true;
}

duk_ret_t matroska_js_interpreter_c::js_execute_LogMsg(duk_context *ctx)
{
//    int n = duk_get_top(ctx); //read total number of args

    const char* arg = duk_to_string(ctx, 0);

    auto interpretor = receive_interpreter_object(ctx);
    interpretor->execute_LogMsg(arg);

    return 0;

}



duk_context* matroska_js_interpreter_c::ms_setup()
{
    duk_context *ctx = duk_create_heap_default();

    duk_push_c_function(ctx, js_execute_GotoAndPlay, 1);
    duk_put_global_string(ctx, CMD_MS_GOTO_AND_PLAY.c_str());

    duk_push_c_function(ctx, js_execute_LogMsg, 1);
    duk_put_global_string(ctx, CMD_MS_LOG_MSG.c_str());

    duk_push_global_object(ctx);
    duk_push_pointer(ctx, this);
    duk_put_prop_literal(ctx, -2, DUK_HIDDEN_SYMBOL("interpreter_obj"));

    return ctx;
}

// see https://datatracker.ietf.org/doc/draft-ietf-cellar-chapter-codecs
//  for a description of existing commands
bool matroska_js_interpreter_c::Interpret( const binary * p_command, size_t i_size )
{
    bool b_result = true;
    std::string sz_command( reinterpret_cast<const char*> (p_command), i_size );

    vlc_debug( l, "command input : %s", sz_command.c_str() );
    bool success = !duk_peval_lstring(ctx, sz_command.c_str(), sz_command.size());
    vlc_debug(l, "duktape:: Evaluation complete");

    if (!success)
    {
        vlc_error(l, "duktape:: Evaluation Failed!\n%s", duk_safe_to_stacktrace(ctx, -1));
    }

    return b_result;
}

} // namespace
