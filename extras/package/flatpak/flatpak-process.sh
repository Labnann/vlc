THIS_SCRIPT_DIR="$(realpath "$(dirname "$0")")"
VLC_SRCPATH="$(realpath "$THIS_SCRIPT_DIR/../../../")"

export PATH="$PATH:$FLATPAK_DEST/usr/bin"
export BUILDCC=gcc


BUILD_DIR=$VLC_SRCPATH/build
PREFIX=$FLATPAK_DEST/usr/local


cd $VLC_SRCPATH
ls -al
echo flatpak-process.sh: PATH is $PATH
echo flatpak-process.sh: current dir is $PWD

for patch in $THIS_SCRIPT_DIR/*.patch; do
  patch -p1 < "$patch"
done

mkdir -p $BUILD_DIR


#Build Contribs
echo flatpak-process.sh: Building Contribs
cd $VLC_SRCPATH/contrib && mkdir -p contr && cd contr && ../bootstrap --prefix=$PREFIX && make .glslang && make -j6


#Build
echo flatpak-process.sh: Building VLC
cd $BUILD_DIR
../bootstrap && mkdir -p installdir
../configure  --prefix=$PREFIX --with-contrib=$PREFIX --host=x86_64-unknown-linux-gnu
make -j6 && echo flatpak-process.sh: vlc build successful

echo flatpak-process.sh: Installing to $FLATPAK_DEST:
make install -j6 && echo flatpak-process.sh: vlc installation complete

echo flatpak-process.sh: fixing links
cd $FLATPAK_DEST
mkdir bin

#bin  include  lib  libexec  share

ln -s $FLATPAK_DEST/usr/local/bin/* $FLATPAK_DEST/bin/
ln -s $FLATPAK_DEST/usr/local/include
ln -s $FLATPAK_DEST/usr/local/lib
ln -s $FLATPAK_DEST/usr/local/libexec
ln -s $FLATPAK_DEST/usr/local/share

echo flatpak-process.sh: Complete
