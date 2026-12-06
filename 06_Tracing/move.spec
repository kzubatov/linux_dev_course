Name: 		move
Version: 	0.0.1
Release: 	alt1
Group:		Other
License:	MIT
URL:		https://github.com/kzubatov/linux_dev_course/tree/master/06_Tracing
Source:		%name-%version.tar.gz
Summary:	File mover with optional deletion protection

BuildRequires:	make gcc

%description
Simple file moving utility with injection-based deletion protection

%prep
%setup -c

%build
make

%install
install -D -m 755 move %buildroot%_bindir/move
install -D -m 755 safemove %buildroot%_bindir/safemove
install -D -m 766 libunlinkprotected.so %buildroot%_libdir/libunlinkprotected.so

%files
%_bindir/%name
%_bindir/safemove
%_libdir/libunlinkprotected.so

%doc README.md

%changelog
* Mon Dec 07 2026 kzubatov <zubatovks@mail.ru> 0.0.1-alt1
- Initial and final release


