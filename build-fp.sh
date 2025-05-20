echo checking net
export BUILDCC=gcc
ls -al
export PATH="$PATH:$PWD/contrib/x86_64-unknown-linux-gnu/bin"
echo PATH is $PATH
echo current dir is $PWD
echo INSTALLDIR is $PWD/build/installdir
cd contrib && mkdir -p contr && cd contr && ../bootstrap && make -j4
cd ../../ && mkdir -p build && cd build && ../bootstrap && mkdir -p installdir
../configure --with-contrib=../contrib/x86_64-unknown-linux-gnu --prefix=$PWD/installdir --host=x86_64-linux-gnu
make -j4
echo Installing:
make install
echo done

