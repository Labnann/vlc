echo script start
THIS_SCRIPT_DIR="$(realpath "$(dirname "$0")")"
VLC_SRCPATH="$(realpath "$THIS_SCRIPT_DIR/../../../")"

export PATH="$PATH:$FLATPAK_DEST/usr/bin"
export BUILDCC=gcc


BUILD_DIR=$FLATPAK_BUILD_DIR/build
CONTRIB_BUILD_DIR=$FLATPAK_BUILD_DIR/contrib
PREFIX=$BUILD_DIR/usr/local

cat $CONTRIB_BUILD_DIR/testing

cd $VLC_SRCPATH
ls -al
echo flatpak-process.sh: PATH is $PATH
echo flatpak-process.sh: current dir is $PWD

for patch in $THIS_SCRIPT_DIR/*.patch; do
  patch -p1 < "$patch"
done

mkdir -p $BUILD_DIR
mkdir -p $PREFIX


#Build Contribs
echo flatpak-process.sh: Building Contribs
cd "$VLC_SRCPATH/contrib" && \
mkdir -p "$CONTRIB_BUILD_DIR/contr" && \
cd "$CONTRIB_BUILD_DIR/contr" && \
[ -f contrib-built ] || { \
    "$VLC_SRCPATH/contrib/bootstrap" --prefix="$PREFIX" && \
    make -j6 && \
    touch contrib-built; \
}

#Build
echo "flatpak-process.sh: Building VLC"
cd "$BUILD_DIR"

if [ ! -f built-before ]; then
    echo "flatpak-process.sh: First time build — bootstrapping and configuring"
    "$VLC_SRCPATH/bootstrap" &&
    "$VLC_SRCPATH/configure" \
        --prefix="$PREFIX" \
        --with-contrib="$PREFIX" \
        --host=x86_64-unknown-linux-gnu
else
    echo "flatpak-process.sh: Rebuilding VLC (incremental)"
fi

make -j6 && echo "flatpak-process.sh: VLC build successful" && touch built-before

echo flatpak-process.sh: Installing to $FLATPAK_DEST
make install -j6 && echo flatpak-process.sh: vlc installation complete

echo flatpak-process.sh: fixing links
cd $FLATPAK_DEST

#bin  include  lib  libexec  share

#ln -s ./usr/local/bin
#ln -s ./usr/local/include
#ln -s ./usr/local/lib
#ln -s ./usr/local/libexec
#ln -s ./usr/local/share

cp -r $PREFIX/* $FLATPAK_DEST/

echo flatpak-process.sh: Complete
