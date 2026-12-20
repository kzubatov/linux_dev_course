Name: 	        lab
Version:        0.0.1
Release:        alt1
Group:	        Other
License:        MIT
URL:	        https://github.com/kzubatov/linux_dev_course/tree/master/09_PatchDiff
Source:	        %name-%version.tar.gz
Summary:        Simple labyrinth generator
Patch1:         0001-custom-size.patch
Patch2:         0002-custom-symbols.patch
Patch3:         0003-custom-seed.patch

BuildRequires:	make gcc

%description
Simple labyrinth generator. Takes custom seed, graphics and size to produce a labyrinth.

%prep
%setup -n %name
%patch1 -p2
%patch2 -p2
%patch3 -p2

%build
%make_build lab

%install
install -D lab %buildroot%_bindir/lab

%files
%_bindir/%name

%changelog
* Sat Dec 19 2026 kzubatov <zubatovks@mail.ru> 0.0.1-alt1
- Initial and final release


