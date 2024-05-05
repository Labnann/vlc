snap:
	export SNAPCRAFT_BUILD_INFO=1
	snapcraft snap --debug

snap-clean:
	snapcraft clean
	rm -rf snap
