// Copyright (C) 2003-2024 VLC authors and VideoLAN
// SPDX-License-Identifier: LGPL-2.1-or-later
//
// chapter_command_script.hpp : MatroskaScript codec for Matroska Chapter Codecs
// Authors: Laurent Aimar <fenrir@via.ecp.fr>
//          Steve Lhomme <steve.lhomme@free.fr>

#ifndef VLC_MKV_CHAPTER_COMMAND_SCRIPT_HPP_
#define VLC_MKV_CHAPTER_COMMAND_SCRIPT_HPP_


#include "chapter_command.hpp"
#include "duk_interface.hpp"

namespace mkv {

class matroska_script_interpreter_common_c
{
public:
    matroska_script_interpreter_common_c( struct vlc_logger *log, chapter_codec_vm & vm_ )
    :l( log )
    ,vm( vm_ )
    {}

    virtual ~matroska_script_interpreter_common_c() = default;

    // DVD command IDs
    virtual bool Interpret( const binary * p_command, size_t i_size ) = 0;

protected:
    struct vlc_logger *l;
    chapter_codec_vm & vm;
};


class matroska_script_interpretor_c : public matroska_script_interpreter_common_c
{
public:
    matroska_script_interpretor_c( struct vlc_logger *log, chapter_codec_vm & vm_ )
    :matroska_script_interpreter_common_c(log, vm_)
    {}

    bool Interpret( const binary * p_command, size_t i_size ) override;

    // Matroska Script commands
    static const std::string CMD_MS_GOTO_AND_PLAY;

};

class matroska_js_interpreter_c : public matroska_script_interpreter_common_c
{
private:
    duk_context* ms_setup();
    bool gotoChapter(int64_t i_chapter_uid);

    //JavaScript access functions
    static duk_ret_t js_execute_GotoAndPlay(duk_context *ctx);
    static duk_ret_t js_execute_LogMsg(duk_context *ctx);

    //Command executors
    bool execute_GotoAndPlay(const std::string &arg);
    bool execute_LogMsg(const std::string &arg);

    duk_context *ctx;

public:
    matroska_js_interpreter_c( struct vlc_logger *log, chapter_codec_vm & vm_ )
    :matroska_script_interpreter_common_c( log, vm_ )
    {
        ctx = ms_setup();
    }

    bool Interpret( const binary * p_command, size_t i_size ) override;

    // MatroskaJS commands
    static const std::string CMD_MS_GOTO_AND_PLAY;
    static const std::string CMD_MS_LOG_MSG;

};


class matroska_script_codec_common_c : public chapter_codec_cmds_c
{
public:

    matroska_script_codec_common_c( struct vlc_logger *log, chapter_codec_vm &vm_, enum chapter_codec_id codec_id)
    :chapter_codec_cmds_c(log, vm_, codec_id)
    {}

    bool Enter();
    bool Leave();

    virtual matroska_script_interpreter_common_c & get_interpreter()=0;
};

class matroska_script_codec_c : public matroska_script_codec_common_c
{
public:
    matroska_script_codec_c( struct vlc_logger *log, chapter_codec_vm & vm_, matroska_script_interpretor_c & interpreter_)
    :matroska_script_codec_common_c( log, vm_, MATROSKA_CHAPTER_CODEC_NATIVE )
    ,interpreter( interpreter_ )
    {}

    matroska_script_interpreter_common_c & get_interpreter() override
    {
        return interpreter;
    }

protected:
    matroska_script_interpretor_c & interpreter;
};

class matroska_js_codec_c : public matroska_script_codec_common_c
{
public:
    matroska_js_codec_c( struct vlc_logger *log, chapter_codec_vm & vm_, matroska_js_interpreter_c & interpreter_)
    :matroska_script_codec_common_c( log, vm_, MATROSKA_CHAPTER_CODEC_MATROSKA_JS)
    ,interpreter( interpreter_ )
    {}

    matroska_script_interpreter_common_c & get_interpreter() override
    {
        return interpreter;
    }

protected:
    matroska_js_interpreter_c & interpreter;
};


} // namespace

#endif // VLC_MKV_CHAPTER_COMMAND_SCRIPT_HPP_
