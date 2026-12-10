Name: 		rhasher
Version: 	0.0.1
Release: 	alt1
Group:		Other
License:	MIT
URL:		https://github.com/kzubatov/linux_dev_course/tree/master/07_Environmental
Source:		%name-%version.tar.gz
Summary:	Simple cli wrapper for rhash lib

BuildRequires:	make gcc librhash-devel libreadline-devel

%description
Simple cli app to calc sha1/tth/md5/md4/etc (see rhasher --help) of string/file

%prep
%setup 

%build
%configure
%make_build

%install
%makeinstall_std

%files
%_bindir/%name

%doc README

%changelog
* Thu Dec 10 2026 kzubatov <zubatovks@mail.ru> 0.0.1-alt1
- Initial and final release


